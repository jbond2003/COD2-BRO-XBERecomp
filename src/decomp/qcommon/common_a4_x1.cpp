// qcommon/common: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// Q_strcat (002B00A0)
// Q_strcat: src added to the end of dest (a buffer of size bytes) with strncpy, the buffer's last byte 0 (an error,
// Com_Error, when dest already fills it); eax, ecx and edx as strncpy leaves them
void Q_strcat(X86Context& c) {
    Push(c, c.esi);  // 002B00A0 push esi
    c.esi = c.eax;  // 002B00A1 mov esi, eax
    c.eax = c.edx;  // 002B00A3 mov eax, edx
    Push(c, c.edi);  // 002B00A5 push edi
    c.edi = c.eax + 0x1u;  // 002B00A6 lea edi, [eax+0x01]
    // 002B00A9 lea esp, [esp] (filler)
loc_002B00B0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B00B0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B00B2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B00B0;  // 002B00B5 jnz 0x002B00B0
    c.eax = c.eax - c.edi;  // 002B00B7 sub eax, edi
    if (int32_t(c.eax) >= int32_t(c.esi)) {  // 002B00BB jl 0x002B00CC
        Push(c, 0x83385Cu);  // 002B00BD push 0x83385C
        Push(c, 0x0u);  // 002B00C2 push 0x00
        CallAt(c, 0x002938F0, 0x002B00C9);  // 002B00C4 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002B00C9 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0xCu);  // 002B00CC mov ecx, [esp+0x0C]
    c.esi = c.esi - c.eax;  // 002B00D0 sub esi, eax
    c.edi = c.eax + c.edx * 1;  // 002B00D2 lea edi, [eax+edx*1]
    c.eax = c.esi - 0x1u;  // 002B00D5 lea eax, [esi-0x01]
    Push(c, c.eax);  // 002B00D8 push eax
    Push(c, c.ecx);  // 002B00D9 push ecx
    Push(c, c.edi);  // 002B00DA push edi
    CallAt(c, 0x001EED80, 0x002B00E0);  // 002B00DB call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002B00E0 add esp, 0x0C
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002B00E3 mov byte ptr [edi+esi*1-0x01], 0x00
    c.edi = Pop(c);  // 002B00E8 pop edi
    c.esi = Pop(c);  // 002B00E9 pop esi
    return Ret(c);  // 002B00EA ret
}

// Q_stricmp (002B00F0)
// Q_stricmp: Q_stricmpn over all of both strings (99999 characters); -1 when either is missing
void Q_stricmp(X86Context& c) {
    if (c.ecx == 0) goto loc_002B0108;  // 002B00F2 jz 0x002B0108
    if (c.eax == 0) goto loc_002B0108;  // 002B00F6 jz 0x002B0108
    Push(c, 0x1869Fu);  // 002B00F8 push 0x1869F
    Push(c, c.eax);  // 002B00FD push eax
    Push(c, c.ecx);  // 002B00FE push ecx
    CallAt(c, 0x000441C0, 0x002B0104);  // 002B00FF call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B0104 add esp, 0x0C
    return Ret(c);  // 002B0107 ret
loc_002B0108:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002B0108 or eax, 0xFFFFFFFF
    return Ret(c);  // 002B010B ret
}

// COM_ParseExt (002B0250)
// COM_ParseExt: the next token of the text at *data_p into the parse session's token (0x008d4ca0: the token's 0x80
// bytes, the line count at +0x80), at most 0x7f characters. White space and // and /* */ comments are passed over,
// counting their new lines; with line breaks not allowed, a new line before the token gives an empty token. A token is
// a double-quoted string (\" for a quote; the new lines in it counted), with +0x88 set anything up to white space, a
// number (digits and points, an exponent; with +0x90 set a leading minus), a name (letters, digits, _ / \ : and .), or
// else the first of the punctuation table's strings (0x008d3aa0) the text starts with, or else one character.
// With +0x8c set the token is a comma-separated one (Com_ParseCommaToken). The line count and the text are kept at
// +0x94 and +0x98, the parse's last and current places at 0x0092efec and 0x009355d4; *data_p is 0 at the end of the
// text. A null data_p is an error (Com_Error, ERR_FATAL). Returns the token; ecx hasNewLines and edx as the game leaves
// them. esp0 is the game's esp at the call (hasNewLines lives in its frame, below it)
void COM_ParseExt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002B0250 push ecx
    Push(c, c.ebx);  // 002B0251 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002B0252 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 002B0256 push ebp
    Push(c, c.edi);  // 002B0257 push edi
    c.edi = 0u;  // 002B0258 xor edi, edi
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0xCu, c.edi);  // 002B025C mov [esp+0x0C], edi
    if (ua == ub) {  // 002B0260 jnz 0x002B0270
        Push(c, 0x83387Cu);  // 002B0262 push 0x83387C
        Push(c, c.edi);  // 002B0267 push edi
        CallAt(c, 0x002938F0, 0x002B026D);  // 002B0268 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002B026D add esp, 0x08
    }
    c.eax = R32(c.ebx);  // 002B0270 mov eax, [ebx]
    ua = c.eax; ub = c.edi;
    c.ebp = R32(0x8D4CA0u);  // 002B0274 mov ebp, [0x008D4CA0]
    W8(c.ebp, uint8_t(0x0u));  // 002B027A mov byte ptr [ebp], 0x00
    if (ua == ub) {  // 002B027E jnz 0x002B0289
        W32(c.ebx, c.edi);  // 002B0280 mov [ebx], edi
        c.edi = Pop(c);  // 002B0282 pop edi
        c.eax = c.ebp;  // 002B0283 mov eax, ebp
        c.ebp = Pop(c);  // 002B0285 pop ebp
        c.ebx = Pop(c);  // 002B0286 pop ebx
        c.ecx = Pop(c);  // 002B0287 pop ecx
        return Ret(c);  // 002B0288 ret
    }
    c.ecx = R32(c.ebp + 0x80u);  // 002B0289 mov ecx, [ebp+0x80]
    W32(c.ebp + 0x94u, c.ecx);  // 002B028F mov [ebp+0x94], ecx
    ua = R32(c.ebp + 0x8Cu); ub = c.edi;
    c.edx = R32(c.ebx);  // 002B029B mov edx, [ebx]
    W32(c.ebp + 0x98u, c.edx);  // 002B029D mov [ebp+0x98], edx
    if (ua != ub) {  // 002B02A3 jz 0x002B02B5
        c.edx = R32(c.esp + 0x18u);  // 002B02A5 mov edx, [esp+0x18]
        c.edi = c.ebx;  // 002B02A9 mov edi, ebx
        CallAt(c, 0x002A9A60, 0x002B02B0);  // 002B02AB call 0x002A9A60
        c.edi = Pop(c);  // 002B02B0 pop edi
        c.ebp = Pop(c);  // 002B02B1 pop ebp
        c.ebx = Pop(c);  // 002B02B2 pop ebx
        c.ecx = Pop(c);  // 002B02B3 pop ecx
        return Ret(c);  // 002B02B4 ret
    }
    Push(c, c.esi);  // 002B02B5 push esi
    c.esi = c.esp + 0x10u;  // 002B02B6 lea esi, [esp+0x10]
    CallAt(c, 0x002A9B30, 0x002B02BF);  // 002B02BA call 0x002A9B30
    if (c.eax == 0) goto loc_002B0341;  // 002B02C1 jz 0x002B0341
loc_002B02C3:
    c.ecx = R32(c.esp + 0x10u);  // 002B02C3 mov ecx, [esp+0x10]
    if (c.ecx != 0) {  // 002B02C9 jz 0x002B02D7
        c.ecx = R32(c.esp + 0x1Cu);  // 002B02CB mov ecx, [esp+0x1C]
        if (c.ecx == 0) goto loc_002B05A3;  // 002B02D1 jz 0x002B05A3
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B02D7 mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) != 0x2Fu) goto loc_002B0353;  // 002B02DC jnz 0x002B0353
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 002B02DE mov dl, byte ptr [eax+0x01]
    if ((c.edx & 0xFF) != (c.ecx & 0xFF)) goto loc_002B02FF;  // 002B02E3 jnz 0x002B02FF
    if ((c.ecx & 0xFF) == 0) goto loc_002B0330;  // 002B02E7 jz 0x002B0330
    // 002B02E9 lea esp, [esp] (filler)
loc_002B02F0:
    if ((c.ecx & 0xFF) == 0xAu) goto loc_002B0330;  // 002B02F3 jz 0x002B0330
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002B02F5 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002B02F8 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B02F0;  // 002B02FB jnz 0x002B02F0
    goto loc_002B0330;  // 002B02FD jmp 0x002B0330
loc_002B02FF:
    if ((c.edx & 0xFF) != 0x2Au) goto loc_002B034F;  // 002B0302 jnz 0x002B034F
    if ((c.ecx & 0xFF) == 0) goto loc_002B0330;  // 002B0306 jz 0x002B0330
loc_002B0308:
    if ((c.ecx & 0xFF) == 0x2Au) {  // 002B030B jnz 0x002B0313
        if (uint32_t(R8(c.eax + 0x1u)) == 0x2Fu) goto loc_002B0328;  // 002B0311 jz 0x002B0328
    }
    if ((c.ecx & 0xFF) == 0xAu) {  // 002B0316 jnz 0x002B031E
        W32(c.ebp + 0x80u, R32(c.ebp + 0x80u) + 1u);  // 002B0318 inc [ebp+0x80]
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002B031E mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002B0321 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B0308;  // 002B0324 jnz 0x002B0308
    goto loc_002B0330;  // 002B0326 jmp 0x002B0330
loc_002B0328:
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002B0330;  // 002B032B jz 0x002B0330
    c.eax = c.eax + 0x2u;  // 002B032D add eax, 0x02
loc_002B0330:
    c.esi = c.esp + 0x10u;  // 002B0330 lea esi, [esp+0x10]
    CallAt(c, 0x002A9B30, 0x002B0339);  // 002B0334 call 0x002A9B30
    ua = c.eax;
    c.ebx = R32(c.esp + 0x18u);  // 002B033B mov ebx, [esp+0x18]
    if (ua != 0) goto loc_002B02C3;  // 002B033F jnz 0x002B02C3
loc_002B0341:
    c.esi = Pop(c);  // 002B0341 pop esi
    c.edi = Pop(c);  // 002B0342 pop edi
    c.eax = c.ebp;  // 002B0343 mov eax, ebp
    c.ebp = Pop(c);  // 002B0345 pop ebp
    W32(c.ebx, 0x0u);  // 002B0346 mov dword ptr [ebx], 0x00
    c.ebx = Pop(c);  // 002B034C pop ebx
    c.ecx = Pop(c);  // 002B034D pop ecx
    return Ret(c);  // 002B034E ret
loc_002B034F:
    c.ebx = R32(c.esp + 0x18u);  // 002B034F mov ebx, [esp+0x18]
loc_002B0353:
    ua = (c.ecx & 0xFF); ub = 0x22u;
    c.edx = R32(0x9355D4u);  // 002B0356 mov edx, [0x009355D4]
    W32(0x92EFECu, c.edx);  // 002B035C mov [0x0092EFEC], edx
    W32(0x9355D4u, c.eax);  // 002B0362 mov [0x009355D4], eax
    if (ua != ub) goto loc_002B03A9;  // 002B0367 jnz 0x002B03A9
    c.eax = c.eax + 1u;  // 002B0369 inc eax
    // 002B036A lea ebx, [ebx] (filler)
loc_002B0370:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B0370 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B0372 inc eax
    if ((c.ecx & 0xFF) == 0x5Cu) {  // 002B0376 jnz 0x002B0382
        if (uint32_t(R8(c.eax)) != 0x22u) goto loc_002B0393;  // 002B037B jnz 0x002B0393
        SetLow8(c.ecx, 0x22u);  // 002B037D mov cl, 0x22
        c.eax = c.eax + 1u;  // 002B037F inc eax
        goto loc_002B039E;  // 002B0380 jmp 0x002B039E
    }
    if ((c.ecx & 0xFF) == 0x22u) goto loc_002B059F;  // 002B0385 jz 0x002B059F
    if ((c.ecx & 0xFF) == 0) goto loc_002B059F;  // 002B038D jz 0x002B059F
loc_002B0393:
    if (uint32_t(R8(c.eax)) != 0xAu) goto loc_002B039E;  // 002B0396 jnz 0x002B039E
    W32(c.ebp + 0x80u, R32(c.ebp + 0x80u) + 1u);  // 002B0398 inc [ebp+0x80]
loc_002B039E:
    if (int32_t(c.edi) >= int32_t(0x7Fu)) goto loc_002B0370;  // 002B03A1 jnl 0x002B0370
    W8(c.edi + c.ebp * 1, uint8_t((c.ecx & 0xFF)));  // 002B03A3 mov byte ptr [edi+ebp*1], cl
    c.edi = c.edi + 1u;  // 002B03A6 inc edi
    goto loc_002B0370;  // 002B03A7 jmp 0x002B0370
loc_002B03A9:
    c.edx = R32(c.ebp + 0x88u);  // 002B03A9 mov edx, [ebp+0x88]
    if (c.edx == 0) goto loc_002B03CA;  // 002B03B1 jz 0x002B03CA
loc_002B03B3:
    if (int32_t(c.edi) < int32_t(0x7Fu)) {  // 002B03B6 jnl 0x002B03BC
        W8(c.edi + c.ebp * 1, uint8_t((c.ecx & 0xFF)));  // 002B03B8 mov byte ptr [edi+ebp*1], cl
        c.edi = c.edi + 1u;  // 002B03BB inc edi
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002B03BC mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002B03BF inc eax
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x20u)) goto loc_002B03B3;  // 002B03C3 jnle 0x002B03B3
    goto loc_002B0595;  // 002B03C5 jmp 0x002B0595
loc_002B03CA:
    if (int8_t((c.ecx & 0xFF)) >= int8_t(0x30u)) {  // 002B03CD jl 0x002B03D4
        if (int8_t((c.ecx & 0xFF)) <= int8_t(0x39u)) goto loc_002B0417;  // 002B03D2 jle 0x002B0417
    }
    c.edx = R32(c.ebp + 0x90u);  // 002B03D4 mov edx, [ebp+0x90]
    if (c.edx == 0) goto loc_002B03F9;  // 002B03DC jz 0x002B03F9
    if ((c.ecx & 0xFF) != 0x2Du) goto loc_002B03F9;  // 002B03E1 jnz 0x002B03F9
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 002B03E3 mov dl, byte ptr [eax+0x01]
    if (int8_t((c.edx & 0xFF)) < int8_t(0x30u)) goto loc_002B04BC;  // 002B03E9 jl 0x002B04BC
    if (int8_t((c.edx & 0xFF)) <= int8_t(0x39u)) goto loc_002B0417;  // 002B03F2 jle 0x002B0417
    goto loc_002B04BC;  // 002B03F4 jmp 0x002B04BC
loc_002B03F9:
    if ((c.ecx & 0xFF) != 0x2Eu) goto loc_002B0485;  // 002B03FC jnz 0x002B0485
    SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 002B0402 mov dl, byte ptr [eax+0x01]
    if (int8_t((c.edx & 0xFF)) < int8_t(0x30u)) goto loc_002B04BC;  // 002B0408 jl 0x002B04BC
    if (int8_t((c.edx & 0xFF)) > int8_t(0x39u)) goto loc_002B04BC;  // 002B0411 jnle 0x002B04BC
loc_002B0417:
    if (int32_t(c.edi) < int32_t(0x7Fu)) {  // 002B041A jnl 0x002B0420
        W8(c.edi + c.ebp * 1, uint8_t((c.ecx & 0xFF)));  // 002B041C mov byte ptr [edi+ebp*1], cl
        c.edi = c.edi + 1u;  // 002B041F inc edi
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002B0420 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002B0423 inc eax
    if (int8_t((c.ecx & 0xFF)) >= int8_t(0x30u)) {  // 002B0427 jl 0x002B042E
        if (int8_t((c.ecx & 0xFF)) <= int8_t(0x39u)) goto loc_002B0417;  // 002B042C jle 0x002B0417
    }
    if ((c.ecx & 0xFF) == 0x2Eu) goto loc_002B0417;  // 002B0431 jz 0x002B0417
    if ((c.ecx & 0xFF) != 0x65u) {  // 002B0436 jz 0x002B0441
        if ((c.ecx & 0xFF) != 0x45u) goto loc_002B0595;  // 002B043B jnz 0x002B0595
    }
    if (int32_t(c.edi) < int32_t(0x7Fu)) {  // 002B0444 jnl 0x002B044A
        W8(c.edi + c.ebp * 1, uint8_t((c.ecx & 0xFF)));  // 002B0446 mov byte ptr [edi+ebp*1], cl
        c.edi = c.edi + 1u;  // 002B0449 inc edi
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002B044A mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002B044D inc eax
    if ((c.ecx & 0xFF) != 0x2Du) {  // 002B0451 jz 0x002B0458
        if ((c.ecx & 0xFF) != 0x2Bu) goto loc_002B0465;  // 002B0456 jnz 0x002B0465
    }
    if (int32_t(c.edi) < int32_t(0x7Fu)) {  // 002B045B jnl 0x002B0461
        W8(c.edi + c.ebp * 1, uint8_t((c.ecx & 0xFF)));  // 002B045D mov byte ptr [edi+ebp*1], cl
        c.edi = c.edi + 1u;  // 002B0460 inc edi
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002B0461 mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002B0464 inc eax
loc_002B0465:
    if (int32_t(c.edi) < int32_t(0x7Fu)) {  // 002B0468 jnl 0x002B046E
        W8(c.edi + c.ebp * 1, uint8_t((c.ecx & 0xFF)));  // 002B046A mov byte ptr [edi+ebp*1], cl
        c.edi = c.edi + 1u;  // 002B046D inc edi
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002B046E mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002B0471 inc eax
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x30u)) goto loc_002B0595;  // 002B0475 jl 0x002B0595
    if (int8_t((c.ecx & 0xFF)) <= int8_t(0x39u)) goto loc_002B0465;  // 002B047E jle 0x002B0465
    goto loc_002B0595;  // 002B0480 jmp 0x002B0595
loc_002B0485:
    if (int8_t((c.ecx & 0xFF)) >= int8_t(0x61u)) {  // 002B0488 jl 0x002B0493
        if (int8_t((c.ecx & 0xFF)) <= int8_t(0x7Au)) goto loc_002B0551;  // 002B048D jle 0x002B0551
    }
    if (int8_t((c.ecx & 0xFF)) >= int8_t(0x41u)) {  // 002B0496 jl 0x002B04A1
        if (int8_t((c.ecx & 0xFF)) <= int8_t(0x5Au)) goto loc_002B0551;  // 002B049B jle 0x002B0551
    }
    if ((c.ecx & 0xFF) == 0x5Fu) goto loc_002B0551;  // 002B04A4 jz 0x002B0551
    if ((c.ecx & 0xFF) == 0x2Fu) goto loc_002B0551;  // 002B04AD jz 0x002B0551
    if ((c.ecx & 0xFF) == 0x5Cu) goto loc_002B0551;  // 002B04B6 jz 0x002B0551
loc_002B04BC:
    c.esi = R32(0x8D3AA0u);  // 002B04BC mov esi, [0x008D3AA0]
    ua = c.esi;
    c.edi = 0x8D3AA0u;  // 002B04C4 mov edi, 0x8D3AA0
    if (ua == 0) goto loc_002B050B;  // 002B04C9 jz 0x002B050B
    goto loc_002B04D0;  // 002B04CB jmp 0x002B04D0
loc_002B04D0:
    c.ecx = c.esi;  // 002B04D0 mov ecx, esi
    c.ebx = c.ecx + 0x1u;  // 002B04D2 lea ebx, [ecx+0x01]
loc_002B04D5:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002B04D5 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002B04D7 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002B04D5;  // 002B04DA jnz 0x002B04D5
    c.ecx = c.ecx - c.ebx;  // 002B04DC sub ecx, ebx
    c.ebp = c.ecx;  // 002B04DE mov ebp, ecx
    c.ecx = 0u;  // 002B04E0 xor ecx, ecx
    if (int32_t(c.ebp) <= 0) goto loc_002B04F3;  // 002B04E4 jle 0x002B04F3
loc_002B04E6:
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 002B04E6 mov dl, byte ptr [ecx+eax*1]
    if ((c.edx & 0xFF) != uint32_t(R8(c.esi + c.ecx * 1))) goto loc_002B04F3;  // 002B04EC jnz 0x002B04F3
    c.ecx = c.ecx + 1u;  // 002B04EE inc ecx
    if (int32_t(c.ecx) < int32_t(c.ebp)) goto loc_002B04E6;  // 002B04F1 jl 0x002B04E6
loc_002B04F3:
    if (c.ecx == c.ebp) goto loc_002B051F;  // 002B04F5 jz 0x002B051F
    c.esi = R32(c.edi + 0x4u);  // 002B04F7 mov esi, [edi+0x04]
    c.edi = c.edi + 0x4u;  // 002B04FA add edi, 0x04
    if (c.esi != 0) goto loc_002B04D0;  // 002B04FF jnz 0x002B04D0
    c.ebp = R32(0x8D4CA0u);  // 002B0501 mov ebp, [0x008D4CA0]
    c.ebx = R32(c.esp + 0x18u);  // 002B0507 mov ebx, [esp+0x18]
loc_002B050B:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B050B mov cl, byte ptr [eax]
    c.esi = Pop(c);  // 002B050D pop esi
    c.eax = c.eax + 1u;  // 002B050E inc eax
    W8(c.ebp, uint8_t((c.ecx & 0xFF)));  // 002B050F mov byte ptr [ebp], cl
    W8(c.ebp + 0x1u, uint8_t(0x0u));  // 002B0512 mov byte ptr [ebp+0x01], 0x00
    W32(c.ebx, c.eax);  // 002B0516 mov [ebx], eax
    c.edi = Pop(c);  // 002B0518 pop edi
    c.eax = c.ebp;  // 002B0519 mov eax, ebp
    c.ebp = Pop(c);  // 002B051B pop ebp
    c.ebx = Pop(c);  // 002B051C pop ebx
    c.ecx = Pop(c);  // 002B051D pop ecx
    return Ret(c);  // 002B051E ret
loc_002B051F:
    c.esi = R32(c.edi);  // 002B051F mov esi, [edi]
    c.edi = R32(0x8D4CA0u);  // 002B0521 mov edi, [0x008D4CA0]
    c.ecx = c.ebp;  // 002B0527 mov ecx, ebp
    c.edx = c.ecx;  // 002B0529 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 002B052B shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 002B052E rep movsd
    c.ecx = c.edx;  // 002B0530 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 002B0532 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002B0535 rep movsb
    c.ecx = R32(0x8D4CA0u);  // 002B0537 mov ecx, [0x008D4CA0]
    W8(c.ecx + c.ebp * 1, uint8_t(0x0u));  // 002B053D mov byte ptr [ecx+ebp*1], 0x00
    c.ebp = c.ebp + c.eax;  // 002B0541 add ebp, eax
    c.eax = R32(c.esp + 0x18u);  // 002B0543 mov eax, [esp+0x18]
    c.esi = Pop(c);  // 002B0547 pop esi
    c.edi = Pop(c);  // 002B0548 pop edi
    W32(c.eax, c.ebp);  // 002B0549 mov [eax], ebp
    c.ebp = Pop(c);  // 002B054B pop ebp
    c.eax = c.ecx;  // 002B054C mov eax, ecx
    c.ebx = Pop(c);  // 002B054E pop ebx
    c.ecx = Pop(c);  // 002B054F pop ecx
    return Ret(c);  // 002B0550 ret
loc_002B0551:
    if (int32_t(c.edi) < int32_t(0x7Fu)) {  // 002B0554 jnl 0x002B055A
        W8(c.edi + c.ebp * 1, uint8_t((c.ecx & 0xFF)));  // 002B0556 mov byte ptr [edi+ebp*1], cl
        c.edi = c.edi + 1u;  // 002B0559 inc edi
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002B055A mov cl, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 002B055D inc eax
    if (int8_t((c.ecx & 0xFF)) >= int8_t(0x61u)) {  // 002B0561 jl 0x002B0568
        if (int8_t((c.ecx & 0xFF)) <= int8_t(0x7Au)) goto loc_002B0551;  // 002B0566 jle 0x002B0551
    }
    if (int8_t((c.ecx & 0xFF)) >= int8_t(0x41u)) {  // 002B056B jl 0x002B0572
        if (int8_t((c.ecx & 0xFF)) <= int8_t(0x5Au)) goto loc_002B0551;  // 002B0570 jle 0x002B0551
    }
    if ((c.ecx & 0xFF) == 0x5Fu) goto loc_002B0551;  // 002B0575 jz 0x002B0551
    if (int8_t((c.ecx & 0xFF)) >= int8_t(0x30u)) {  // 002B057A jl 0x002B0581
        if (int8_t((c.ecx & 0xFF)) <= int8_t(0x39u)) goto loc_002B0551;  // 002B057F jle 0x002B0551
    }
    if ((c.ecx & 0xFF) == 0x2Fu) goto loc_002B0551;  // 002B0584 jz 0x002B0551
    if ((c.ecx & 0xFF) == 0x5Cu) goto loc_002B0551;  // 002B0589 jz 0x002B0551
    if ((c.ecx & 0xFF) == 0x3Au) goto loc_002B0551;  // 002B058E jz 0x002B0551
    if ((c.ecx & 0xFF) == 0x2Eu) goto loc_002B0551;  // 002B0593 jz 0x002B0551
loc_002B0595:
    if (c.edi != 0x80u) goto loc_002B059F;  // 002B059B jnz 0x002B059F
    c.edi = 0u;  // 002B059D xor edi, edi
loc_002B059F:
    W8(c.edi + c.ebp * 1, uint8_t(0x0u));  // 002B059F mov byte ptr [edi+ebp*1], 0x00
loc_002B05A3:
    c.esi = Pop(c);  // 002B05A3 pop esi
    W32(c.ebx, c.eax);  // 002B05A4 mov [ebx], eax
    c.edi = Pop(c);  // 002B05A6 pop edi
    c.eax = c.ebp;  // 002B05A7 mov eax, ebp
    c.ebp = Pop(c);  // 002B05A9 pop ebp
    c.ebx = Pop(c);  // 002B05AA pop ebx
    c.ecx = Pop(c);  // 002B05AB pop ecx
    return Ret(c);  // 002B05AC ret
}

// Cmd_ArgsBuffer (002B1E50)
// Cmd_ArgsBuffer: the command's arguments from the first on (Cmd_ArgsFrom) copied into buffer, at most size - 1
// characters and a 0; eax, ecx and edx as strncpy leaves them
void Cmd_ArgsBuffer(X86Context& c) {
    c.eax = 0x1u;  // 002B1E50 mov eax, 0x01
    CallAt(c, 0x002AAA10, 0x002B1E5A);  // 002B1E55 call 0x002AAA10
    c.ecx = c.esi - 0x1u;  // 002B1E5A lea ecx, [esi-0x01]
    Push(c, c.ecx);  // 002B1E5D push ecx
    Push(c, c.eax);  // 002B1E5E push eax
    Push(c, c.edi);  // 002B1E5F push edi
    CallAt(c, 0x001EED80, 0x002B1E65);  // 002B1E60 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002B1E65 add esp, 0x0C
    W8(c.edi + c.esi * 1 - 0x1u, uint8_t(0x0u));  // 002B1E68 mov byte ptr [edi+esi*1-0x01], 0x00
    return Ret(c);  // 002B1E6D ret
}

// Cmd_ExecuteRegisteredCommand (002B1EB0): a registered command found by name and run (in: EAX)
void Cmd_ExecuteRegisteredCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 002B1EB0 push 0x00
    W32(0x927F50u, c.eax);  // 002B1EB2 mov [0x00927F50], eax
    CallAt(c, 0x002AA8B0, 0x002B1EBC);  // 002B1EB7 call 0x002AA8B0
    c.eax = R32(0x934248u);  // 002B1EBC mov eax, [0x00934248]
    c.esp = c.esp + 0x4u;  // 002B1EC1 add esp, 0x04
    if (c.eax == 0) goto loc_002B1F2D;  // 002B1EC6 jz 0x002B1F2D
    c.eax = R32(0x9284E4u);  // 002B1EC8 mov eax, [0x009284E4]
    ua = c.eax;
    Push(c, c.edi);  // 002B1ECF push edi
    c.edi = 0x9284E4u;  // 002B1ED0 mov edi, 0x9284E4
    if (ua == 0) goto loc_002B1F2C;  // 002B1ED5 jz 0x002B1F2C
    c.ecx = R32(0x92DF90u);  // 002B1ED7 mov ecx, [0x0092DF90]
    Push(c, c.esi);  // 002B1EDD push esi
    // 002B1EDE mov edi, edi (filler)
loc_002B1EE0:
    ua = c.ecx;
    c.esi = R32(c.edi);  // 002B1EE2 mov esi, [edi]
    c.eax = R32(c.esi + 0x4u);  // 002B1EE4 mov eax, [esi+0x04]
    if (ua == 0) goto loc_002B1F06;  // 002B1EE7 jz 0x002B1F06
    if (c.eax == 0) goto loc_002B1F06;  // 002B1EEB jz 0x002B1F06
    Push(c, 0x1869Fu);  // 002B1EED push 0x1869F
    Push(c, c.eax);  // 002B1EF2 push eax
    Push(c, c.ecx);  // 002B1EF3 push ecx
    CallAt(c, 0x000441C0, 0x002B1EF9);  // 002B1EF4 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B1EF9 add esp, 0x0C
    if (c.eax == 0) goto loc_002B1F10;  // 002B1EFE jz 0x002B1F10
    c.ecx = R32(0x92DF90u);  // 002B1F00 mov ecx, [0x0092DF90]
loc_002B1F06:
    ua = R32(c.esi); ub = 0x0u;
    c.edi = c.esi;  // 002B1F09 mov edi, esi
    if (ua != ub) goto loc_002B1EE0;  // 002B1F0B jnz 0x002B1EE0
    c.esi = Pop(c);  // 002B1F0D pop esi
    c.edi = Pop(c);  // 002B1F0E pop edi
    return Ret(c);  // 002B1F0F ret
loc_002B1F10:
    c.eax = R32(c.esi);  // 002B1F10 mov eax, [esi]
    W32(c.edi, c.eax);  // 002B1F12 mov [edi], eax
    c.ecx = R32(0x9284E4u);  // 002B1F14 mov ecx, [0x009284E4]
    W32(c.esi, c.ecx);  // 002B1F1A mov [esi], ecx
    W32(0x9284E4u, c.esi);  // 002B1F1C mov [0x009284E4], esi
    c.esi = R32(c.esi + 0x8u);  // 002B1F22 mov esi, [esi+0x08]
    if (c.esi != 0) {  // 002B1F27 jz 0x002B1F2B
        CallAt(c, c.esi, 0x002B1F2B);  // 002B1F29 call esi
    }
    c.esi = Pop(c);  // 002B1F2B pop esi
loc_002B1F2C:
    c.edi = Pop(c);  // 002B1F2C pop edi
loc_002B1F2D:
    return Ret(c);  // 002B1F2D ret
}

// Loc_PopSemicolonToken (002B86B0): the text up to the next semicolon taken off a string (in: ECX, ESI)
void Loc_PopSemicolonToken(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002B86B0 push ecx
    Push(c, c.ebx);  // 002B86B1 push ebx
    c.ebx = R32(c.esi + 0x18u);  // 002B86B2 mov ebx, [esi+0x18]
    ua = c.ebx; ub = 0x10u;
    c.edx = c.esi + 0x4u;  // 002B86B8 lea edx, [esi+0x04]
    if (ua >= ub) {  // 002B86BB jb 0x002B86C1
        c.eax = R32(c.edx);  // 002B86BD mov eax, [edx]
        goto loc_002B86C3;  // 002B86BF jmp 0x002B86C3
    }
    c.eax = c.edx;  // 002B86C1 mov eax, edx
loc_002B86C3:
    Push(c, c.edi);  // 002B86C3 push edi
    c.edi = c.eax + 0x1u;  // 002B86C4 lea edi, [eax+0x01]
loc_002B86C7:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002B86C7 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B86C9 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002B86C7;  // 002B86CC jnz 0x002B86C7
    ua = c.eax; ub = c.edi;
    c.eax = c.eax - c.edi;  // 002B86CE sub eax, edi
    W32(c.esp + 0x8u, c.eax);  // 002B86D0 mov [esp+0x08], eax
    c.edi = Pop(c);  // 002B86D4 pop edi
    if (ua == ub) {  // 002B86D5 jnz 0x002B86DC
        c.eax = 0u;  // 002B86D7 xor eax, eax
        c.ebx = Pop(c);  // 002B86D9 pop ebx
        c.ecx = Pop(c);  // 002B86DA pop ecx
        return Ret(c);  // 002B86DB ret
    }
    if (c.ebx >= 0x10u) {  // 002B86DF jb 0x002B86E3
        c.edx = R32(c.edx);  // 002B86E1 mov edx, [edx]
    }
    Push(c, 0x7Fu);  // 002B86E3 push 0x7F
    Push(c, c.edx);  // 002B86E5 push edx
    Push(c, 0x98BB78u);  // 002B86E6 push 0x98BB78
    CallAt(c, 0x001EED80, 0x002B86F0);  // 002B86EB call 0x001EED80
    Push(c, 0x3Bu);  // 002B86F0 push 0x3B
    Push(c, 0x98BB78u);  // 002B86F2 push 0x98BB78
    W8(0x98BBF7u, uint8_t(0x0u));  // 002B86F7 mov byte ptr [0x0098BBF7], 0x00
    CallAt(c, 0x001EF5E0, 0x002B8703);  // 002B86FE call 0x001EF5E0
    c.esp = c.esp + 0x14u;  // 002B8703 add esp, 0x14
    ua = c.eax;
    c.ecx = c.esi;  // 002B8708 mov ecx, esi
    if (ua != 0) {  // 002B870A jz 0x002B8725
        W8(c.eax, uint8_t(0x0u));  // 002B870C mov byte ptr [eax], 0x00
        c.eax = c.eax - 0x98BB78u;  // 002B870F sub eax, 0x98BB78
        c.eax = c.eax + 1u;  // 002B8714 inc eax
        Push(c, c.eax);  // 002B8715 push eax
        Push(c, 0x0u);  // 002B8716 push 0x00
        CallAt(c, 0x00015110, 0x002B871D);  // 002B8718 call 0x00015110
        c.eax = 0x98BB78u;  // 002B871D mov eax, 0x98BB78
        c.ebx = Pop(c);  // 002B8722 pop ebx
        c.ecx = Pop(c);  // 002B8723 pop ecx
        return Ret(c);  // 002B8724 ret
    }
    Push(c, 0xFFFFFFFFu);  // 002B8725 push 0xFFFFFFFF
    Push(c, 0x0u);  // 002B8727 push 0x00
    CallAt(c, 0x00015110, 0x002B872E);  // 002B8729 call 0x00015110
    c.eax = 0x98BB78u;  // 002B872E mov eax, 0x98BB78
    c.ebx = Pop(c);  // 002B8733 pop ebx
    c.ecx = Pop(c);  // 002B8734 pop ecx
    return Ret(c);  // 002B8735 ret
}

// String_HashNoCase (00024440)
// String_HashNoCase (eax the string): rotate-left-5 xor hash of its characters, upper case ones folded to lower case
// (the C library's isupper/tolower)
void String_HashNoCase(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00024440 push esi
    c.esi = c.eax;  // 00024441 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00024443 mov al, byte ptr [esi]
    Push(c, c.edi);  // 00024445 push edi
    c.edi = 0u;  // 00024446 xor edi, edi
    if ((c.eax & 0xFF) == 0) goto loc_00024489;  // 0002444A jz 0x00024489
    // 0002444C lea esp, [esp] (filler)
loc_00024450:
    c.eax = uint32_t(R8(c.esi));  // 00024450 movzx eax, byte ptr [esi]
    Push(c, c.eax);  // 00024453 push eax
    CallAt(c, 0x001EEF49, 0x00024459);  // 00024454 call 0x001EEF49
    c.esp = c.esp + 0x4u;  // 00024459 add esp, 0x04
    if (c.eax != 0) {  // 0002445E jz 0x0002446E
        c.ecx = uint32_t(R8(c.esi));  // 00024460 movzx ecx, byte ptr [esi]
        Push(c, c.ecx);  // 00024463 push ecx
        CallAt(c, 0x001EED48, 0x00024469);  // 00024464 call 0x001EED48
        c.esp = c.esp + 0x4u;  // 00024469 add esp, 0x04
        goto loc_00024470;  // 0002446C jmp 0x00024470
    }
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0002446E mov al, byte ptr [esi]
loc_00024470:
    c.edx = c.edi;  // 00024470 mov edx, edi
    c.edx = c.edx >> 27u;  // 00024472 shr edx, 0x1B
    c.edi = c.edi << 5u;  // 00024475 shl edi, 0x05
    c.edx = c.edx | c.edi;  // 00024478 or edx, edi
    c.eax = (c.eax & 0xFF);  // 0002447A movzx eax, al
    c.edx = c.edx ^ c.eax;  // 0002447D xor edx, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 0002447F mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 00024482 inc esi
    ua = (c.eax & 0xFF);
    c.edi = c.edx;  // 00024485 mov edi, edx
    if (ua != 0) goto loc_00024450;  // 00024487 jnz 0x00024450
loc_00024489:
    c.eax = c.edi;  // 00024489 mov eax, edi
    c.edi = Pop(c);  // 0002448B pop edi
    c.esi = Pop(c);  // 0002448C pop esi
    return Ret(c);  // 0002448D ret
}

// Func_00042C20 (00042C20)
// Z_MallocDebug: Z_Malloc (0x00042cb0); the size on the stack
void Func_00042C20(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00042C20 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00042C24 push eax
    CallAt(c, 0x00042CB0, 0x00042C2A);  // 00042C25 call 0x00042CB0
    c.esp = c.esp + 0x4u;  // 00042C2A add esp, 0x04
    return Ret(c);  // 00042C2D ret
}

// Q_stricmpn (000441C0)
// Q_stricmpn: two strings compared without case (A-Z, signed characters) for at most n characters: 0 when they match,
// else the difference of the first two characters that differ (made lower case). ecx the last character of s2 read
// and edx the place reached in s1, as the game leaves them
void Q_stricmpn(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000441C0 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 000441C4 push ebx
    Push(c, c.esi);  // 000441C5 push esi
    c.esi = R32(c.esp + 0x10u);  // 000441C6 mov esi, [esp+0x10]
    Push(c, c.edi);  // 000441CA push edi
    c.edi = R32(c.esp + 0x18u);  // 000441CB mov edi, [esp+0x18]
loc_000441D0:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 000441D0 movsx eax, byte ptr [edx]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 000441D3 movsx ecx, byte ptr [esi]
    c.edx = c.edx + 1u;  // 000441D6 inc edx
    c.esi = c.esi + 1u;  // 000441D7 inc esi
    c.ebx = c.edi;  // 000441D8 mov ebx, edi
    c.edi = c.edi - 1u;  // 000441DA dec edi
    if (c.ebx == 0) goto loc_00044205;  // 000441DD jz 0x00044205
    if (c.eax == c.ecx) goto loc_00044201;  // 000441E1 jz 0x00044201
    if (int32_t(c.eax) < int32_t(0x41u)) goto loc_000441F0;  // 000441E6 jl 0x000441F0
    if (int32_t(c.eax) > int32_t(0x5Au)) goto loc_000441F0;  // 000441EB jnle 0x000441F0
    c.eax = c.eax + 0x20u;  // 000441ED add eax, 0x20
loc_000441F0:
    if (int32_t(c.ecx) < int32_t(0x41u)) goto loc_000441FD;  // 000441F3 jl 0x000441FD
    if (int32_t(c.ecx) > int32_t(0x5Au)) goto loc_000441FD;  // 000441F8 jnle 0x000441FD
    c.ecx = c.ecx + 0x20u;  // 000441FA add ecx, 0x20
loc_000441FD:
    if (c.eax != c.ecx) goto loc_0004420B;  // 000441FF jnz 0x0004420B
loc_00044201:
    if (c.eax != 0) goto loc_000441D0;  // 00044203 jnz 0x000441D0
loc_00044205:
    c.edi = Pop(c);  // 00044205 pop edi
    c.esi = Pop(c);  // 00044206 pop esi
    c.eax = 0u;  // 00044207 xor eax, eax
    c.ebx = Pop(c);  // 00044209 pop ebx
    return Ret(c);  // 0004420A ret
loc_0004420B:
    c.edi = Pop(c);  // 0004420B pop edi
    c.esi = Pop(c);  // 0004420C pop esi
    c.eax = c.eax - c.ecx;  // 0004420D sub eax, ecx
    c.ebx = Pop(c);  // 0004420F pop ebx
    return Ret(c);  // 00044210 ret
}

// Q_strncpyLen (000442E0)
// Q_strncpyLen: src copied into dest, at most max characters, dest ended with 0 and the count written to *length.
// Returns length, or dest when src is missing or empty; ecx the count and edx as the game leaves them
void Q_strncpyLen(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000442E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 000442E4 push esi
    c.esi = R32(c.esp + 0x14u);  // 000442E5 mov esi, [esp+0x14]
    c.ecx = 0u;  // 000442E9 xor ecx, ecx
    if (c.esi == 0) goto loc_0004431E;  // 000442ED jz 0x0004431E
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_0004431E;  // 000442F2 jz 0x0004431E
    Push(c, c.edi);  // 000442F4 push edi
    c.edi = R32(c.esp + 0x14u);  // 000442F5 mov edi, [esp+0x14]
    // 000442F9 lea esp, [esp] (filler)
loc_00044300:
    if (int32_t(c.ecx) < int32_t(c.edi)) {  // 00044302 jnl 0x00044312
        SetLow8(c.edx, uint32_t(R8(c.esi)));  // 00044304 mov dl, byte ptr [esi]
        W8(c.eax, uint8_t((c.edx & 0xFF)));  // 00044306 mov byte ptr [eax], dl
        SetLow8(c.edx, uint32_t(R8(c.esi + 0x1u)));  // 00044308 mov dl, byte ptr [esi+0x01]
        c.eax = c.eax + 1u;  // 0004430B inc eax
        c.esi = c.esi + 1u;  // 0004430C inc esi
        c.ecx = c.ecx + 1u;  // 0004430D inc ecx
        if ((c.edx & 0xFF) != 0) goto loc_00044300;  // 00044310 jnz 0x00044300
    }
    W8(c.eax, uint8_t(0x0u));  // 00044312 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x10u);  // 00044315 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 00044319 pop edi
    W32(c.eax, c.ecx);  // 0004431A mov [eax], ecx
    c.esi = Pop(c);  // 0004431C pop esi
    return Ret(c);  // 0004431D ret
loc_0004431E:
    c.edx = R32(c.esp + 0xCu);  // 0004431E mov edx, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00044322 mov byte ptr [eax], 0x00
    W32(c.edx, c.ecx);  // 00044325 mov [edx], ecx
    c.esi = Pop(c);  // 00044327 pop esi
    return Ret(c);  // 00044328 ret
}

// Q_strncpySubLen (000443E0)
// Q_strncpySubLen: up to count characters of src from start copied into dest (stopping at src's end, and at max - 1
// characters from the start of src), dest ended with 0 and the copied count written to *length; nothing at all when
// start is not below max. Returns length (start when nothing was done); ecx as the game leaves it
void Q_strncpySubLen(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 000443E0 mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x18u);  // 000443E4 mov edx, [esp+0x18]
    if (int32_t(c.eax) >= int32_t(c.edx)) goto loc_0004442E;  // 000443EA jnl 0x0004442E
    c.ecx = R32(c.esp + 0x14u);  // 000443EC mov ecx, [esp+0x14]
    Push(c, c.ebp);  // 000443F0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 000443F1 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 000443F5 push esi
    c.ecx = c.ecx + c.eax;  // 000443F6 add ecx, eax
    c.esi = c.edx - 0x1u;  // 000443F8 lea esi, [edx-0x01]
    if (int32_t(c.esi) >= int32_t(c.ecx)) c.esi = c.ecx;  // 000443FD cmovnl esi, ecx
    c.edx = 0u;  // 00044400 xor edx, edx
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_00044422;  // 00044404 jnl 0x00044422
    Push(c, c.ebx);  // 00044406 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00044407 mov ebx, [esp+0x18]
    Push(c, c.edi);  // 0004440B push edi
    c.edi = c.ebp;  // 0004440C mov edi, ebp
    c.edi = c.edi - c.eax;  // 0004440E sub edi, eax
loc_00044410:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1)));  // 00044410 mov cl, byte ptr [eax+ebx*1]
    if ((c.ecx & 0xFF) != 0) {  // 00044415 jz 0x00044420
        W8(c.edi + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 00044417 mov byte ptr [edi+eax*1], cl
        c.eax = c.eax + 1u;  // 0004441A inc eax
        c.edx = c.edx + 1u;  // 0004441B inc edx
        if (int32_t(c.eax) < int32_t(c.esi)) goto loc_00044410;  // 0004441E jl 0x00044410
    }
    c.edi = Pop(c);  // 00044420 pop edi
    c.ebx = Pop(c);  // 00044421 pop ebx
loc_00044422:
    c.eax = R32(c.esp + 0x10u);  // 00044422 mov eax, [esp+0x10]
    W32(c.eax, c.edx);  // 00044426 mov [eax], edx
    c.esi = Pop(c);  // 00044428 pop esi
    W8(c.edx + c.ebp * 1, uint8_t(0x0u));  // 00044429 mov byte ptr [edx+ebp*1], 0x00
    c.ebp = Pop(c);  // 0004442D pop ebp
loc_0004442E:
    return Ret(c);  // 0004442E ret
}

// Cmd_ScreenshotHigh_f (00235C20)
// Cmd_ScreenshotHigh_f: unless a screenshot is pending (0x95f6c0), the high one asked for (0x95f6bc and the
// renderer's +0x20 set, 0x897954 zero)
void Cmd_ScreenshotHigh_f(X86Context& c) {
    c.eax = R32(0x95F6C0u);  // 00235C20 mov eax, [0x0095F6C0]
    if (c.eax == 0) {  // 00235C27 jnz 0x00235C47
        c.ecx = R32(0x93FCD8u);  // 00235C29 mov ecx, [0x0093FCD8]
        c.xmm[0] = X86Xmm{};  // 00235C2F xorps xmm0, xmm0
        c.eax = 0x1u;  // 00235C32 mov eax, 0x01
        W32(0x95F6BCu, c.eax);  // 00235C37 mov [0x0095F6BC], eax
        W32(c.ecx + 0x20u, c.eax);  // 00235C3C mov [ecx+0x20], eax
        W32(0x897954u, c.xmm[0].u[0]);  // 00235C3F movss [0x00897954], xmm0
    }
    return Ret(c);  // 00235C47 ret
}

// Q_strcpy (00248830)
// Q_strcpy (dst, src): src copied into dst with its terminator (eax ends past it, edx dst - src)
void Q_strcpy(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00248830 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00248834 mov edx, [esp+0x04]
    c.edx = c.edx - c.eax;  // 00248838 sub edx, eax
    // 0024883A lea ebx, [ebx] (filler)
loc_00248840:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00248840 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 00248842 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 00248845 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00248840;  // 00248848 jnz 0x00248840
    return Ret(c);  // 0024884A ret
}

// Q_EmptyUnused_248880 (00248880): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_248880(X86Context& c) {
    return Ret(c);  // 00248880 ret
}

// Q_EmptyUnused_248890 (00248890): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_248890(X86Context& c) {
    return Ret(c);  // 00248890 ret
}

// Q_EmptyUnused_2488A0 (002488A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_2488A0(X86Context& c) {
    return Ret(c);  // 002488A0 ret
}

// Q_EmptyUnused_2488B0 (002488B0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_2488B0(X86Context& c) {
    return Ret(c);  // 002488B0 ret
}

// Cmd_Fog_f (002516E0): the fog command: its arguments concatenated and given to G_SetFog
void Cmd_Fog_f(X86Context& c) {
    Push(c, c.esi);  // 002516E0 push esi
    c.ecx = 0x1u;  // 002516E1 mov ecx, 0x01
    CallAt(c, 0x0024D250, 0x002516EB);  // 002516E6 call 0x0024D250
    c.esi = c.eax;  // 002516EB mov esi, eax
    CallAt(c, 0x00250A70, 0x002516F2);  // 002516ED call 0x00250A70
    c.esi = Pop(c);  // 002516F2 pop esi
    return Ret(c);  // 002516F3 ret
}

// Cmd_EmptyUnused_28CCE0 (0028CCE0)
void Cmd_EmptyUnused_28CCE0(X86Context& c) {
    return Ret(c);  // 0028CCE0 ret
}

// Cmd_PakRender_f (0028CD40)
void Cmd_PakRender_f(X86Context& c) {
    c.eax = R32(0x95F638u);  // 0028CD40 mov eax, [0x0095F638]
    c.ecx = R32(c.eax);  // 0028CD45 mov ecx, [eax]
    c.edx = R32(c.eax);  // 0028CD47 mov edx, [eax]
    c.ecx = ~c.ecx;  // 0028CD49 not ecx
    c.ecx = c.ecx ^ c.edx;  // 0028CD4B xor ecx, edx
    c.ecx = c.ecx & 0x1u;  // 0028CD4D and ecx, 0x01
    c.edx = c.edx ^ c.ecx;  // 0028CD50 xor edx, ecx
    W32(c.eax, c.edx);  // 0028CD52 mov [eax], edx
    return Ret(c);  // 0028CD54 ret
}

// Z_FreeIfSet_28D7C0 (0028D7C0): Z_Free of eax when it is set (in: EAX)
void Z_FreeIfSet_28D7C0(X86Context& c) {
    if (c.eax != 0) {  // 0028D7C2 jz 0x0028D7CB
        Push(c, c.eax);  // 0028D7C4 push eax
        CallAt(c, 0x000428D0, 0x0028D7CA);  // 0028D7C5 call 0x000428D0
        c.ecx = Pop(c);  // 0028D7CA pop ecx
    }
    return Ret(c);  // 0028D7CB ret
}

// MatrixMultiply43To44 (00295060)
// MatrixMultiply43To44: out (4x4) = a (a 4x4's three axes and translation, rows 16 bytes apart) * b (4x3), each
// element the sum of its three products in the game's order (b's translation added to the translation row), the
// fourth column 0, 0, 0, 1 (0x0083eb20); xmm0 and xmm1 the last value and product
void MatrixMultiply43To44(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx));  // 00295060 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 00295064 mulss xmm0, [eax]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00295068 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 0029506D mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295072 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 00295076 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0029507B mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295080 addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 00295084 movss [edx], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 00295088 movss xmm0, dword ptr [ecx+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 0029508D mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 00295092 movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00295097 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029509B addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 0029509F movss xmm1, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002950A4 mulss xmm1, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002950A9 addss xmm0, xmm1
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 002950AD movss [edx+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 002950B2 movss xmm0, dword ptr [ecx+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 002950B7 mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 002950BC movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002950C1 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002950C5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 002950C9 movss xmm1, dword ptr [ecx+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002950CE mulss xmm1, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002950D3 addss xmm0, xmm1
    W32(c.edx + 0x20u, c.xmm[0].u[0]);  // 002950D7 movss [edx+0x20], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002950DC movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 002950E1 mulss xmm0, [eax+0x10]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 002950E6 movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002950EB mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002950F0 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002950F4 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx));  // 002950F9 mulss xmm1, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002950FD addss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 00295101 movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 00295106 movss xmm0, dword ptr [ecx+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x1Cu));  // 0029510B mulss xmm0, [eax+0x1C]
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 00295110 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 00295115 mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029511A addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 0029511E movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00295123 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295128 addss xmm0, xmm1
    W32(c.edx + 0x14u, c.xmm[0].u[0]);  // 0029512C movss [edx+0x14], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x28u));  // 00295131 movss xmm0, dword ptr [ecx+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x1Cu));  // 00295136 mulss xmm0, [eax+0x1C]
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 0029513B movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 00295140 mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295145 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 00295149 movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0029514E mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295153 addss xmm0, xmm1
    W32(c.edx + 0x24u, c.xmm[0].u[0]);  // 00295157 movss [edx+0x24], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 0029515C movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 00295160 mulss xmm0, [eax+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00295165 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 0029516A mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029516F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 00295173 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 00295178 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029517D addss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 00295181 movss [edx+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 00295186 movss xmm0, dword ptr [ecx+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 0029518B mulss xmm0, [eax+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 00295190 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 00295195 mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029519A addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 0029519E movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002951A3 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002951A8 addss xmm0, xmm1
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 002951AC movss [edx+0x18], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x28u));  // 002951B1 movss xmm0, dword ptr [ecx+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 002951B6 mulss xmm0, [eax+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 002951BB movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 002951C0 mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002951C5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 002951C9 movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002951CE mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002951D3 addss xmm0, xmm1
    W32(c.edx + 0x28u, c.xmm[0].u[0]);  // 002951D7 movss [edx+0x28], xmm0
    c.xmm[0] = X86Xmm{};  // 002951DC xorps xmm0, xmm0
    W32(c.edx + 0xCu, c.xmm[0].u[0]);  // 002951DF movss [edx+0x0C], xmm0
    W32(c.edx + 0x1Cu, c.xmm[0].u[0]);  // 002951E4 movss [edx+0x1C], xmm0
    W32(c.edx + 0x2Cu, c.xmm[0].u[0]);  // 002951E9 movss [edx+0x2C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x30u));  // 002951EE movss xmm0, dword ptr [ecx+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 002951F3 mulss xmm0, [eax]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002951F7 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x38u));  // 002951FC mulss xmm1, [ecx+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295201 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x34u));  // 00295205 movss xmm1, dword ptr [ecx+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 0029520A mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029520F addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x24u));  // 00295213 addss xmm0, [eax+0x24]
    W32(c.edx + 0x30u, c.xmm[0].u[0]);  // 00295218 movss [edx+0x30], xmm0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 0029521D movss xmm0, dword ptr [eax+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x38u));  // 00295222 mulss xmm0, [ecx+0x38]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 00295227 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x34u));  // 0029522C mulss xmm1, [ecx+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295231 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00295235 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x30u));  // 0029523A mulss xmm1, [ecx+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029523F addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x28u));  // 00295243 addss xmm0, [eax+0x28]
    W32(c.edx + 0x34u, c.xmm[0].u[0]);  // 00295248 movss [edx+0x34], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x30u));  // 0029524D movss xmm0, dword ptr [ecx+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 00295252 mulss xmm0, [eax+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x38u));  // 00295257 movss xmm1, dword ptr [ecx+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x20u));  // 0029525C mulss xmm1, [eax+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295261 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x34u));  // 00295265 movss xmm1, dword ptr [ecx+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 0029526A mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029526F addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x2Cu));  // 00295273 addss xmm0, [eax+0x2C]
    W32(c.edx + 0x38u, c.xmm[0].u[0]);  // 00295278 movss [edx+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0029527D movss xmm0, dword ptr [0x0083EB20]
    W32(c.edx + 0x3Cu, c.xmm[0].u[0]);  // 00295285 movss [edx+0x3C], xmm0
    return Ret(c);  // 0029528A ret
}

// COM_GetExtension (00295E00)
// COM_GetExtension: what follows a name's last dot, "" when there is none or a / or \ comes after it; ecx's low byte
// (0) and edx (the name's end) as the game leaves them
void COM_GetExtension(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 00295E00 mov cl, byte ptr [edx]
    ua = (c.ecx & 0xFF);
    c.eax = 0x82DFEBu;  // 00295E04 mov eax, 0x82DFEB
    if (ua == 0) goto loc_00295E31;  // 00295E09 jz 0x00295E31
    goto loc_00295E10;  // 00295E0B jmp 0x00295E10
loc_00295E10:
    if ((c.ecx & 0xFF) == 0x2Eu) {  // 00295E13 jnz 0x00295E1A
        c.eax = c.edx + 0x1u;  // 00295E15 lea eax, [edx+0x01]
        goto loc_00295E29;  // 00295E18 jmp 0x00295E29
    }
    if ((c.ecx & 0xFF) != 0x2Fu) {  // 00295E1D jz 0x00295E24
        if ((c.ecx & 0xFF) != 0x5Cu) goto loc_00295E29;  // 00295E22 jnz 0x00295E29
    }
    c.eax = 0x82DFEBu;  // 00295E24 mov eax, 0x82DFEB
loc_00295E29:
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 00295E29 mov cl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 00295E2C inc edx
    if ((c.ecx & 0xFF) != 0) goto loc_00295E10;  // 00295E2F jnz 0x00295E10
loc_00295E31:
    return Ret(c);  // 00295E31 ret
}

// FS_HandleForFile (00295F30)
// FS_HandleForFile: the first free file handle (fsh, 0x120 bytes each from 0x009477a0, free when its first word is 0):
// of handles 1 and 2 for a normal file; none for the other kind (eax not 0), an error (Com_Error) and -1 when there is
// none free. ecx the handles looked at and edx their count, as the game leaves them
void FS_HandleForFile(X86Context& c) {
    uint32_t ua = 0;
    ua = c.eax;
    Push(c, c.esi);  // 00295F32 push esi
    if (ua != 0) {  // 00295F33 jz 0x00295F3E
        c.esi = 0x3u;  // 00295F35 mov esi, 0x03
        c.edx = 0u;  // 00295F3A xor edx, edx
        goto loc_00295F48;  // 00295F3C jmp 0x00295F48
    }
    c.esi = 0x1u;  // 00295F3E mov esi, 0x01
    c.edx = 0x2u;  // 00295F43 mov edx, 0x02
loc_00295F48:
    c.ecx = 0u;  // 00295F48 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_00295F6F;  // 00295F4C jle 0x00295F6F
    c.eax = c.esi + c.esi * 8;  // 00295F4E lea eax, [esi+esi*8]
    c.eax = c.eax << 5u;  // 00295F51 shl eax, 0x05
    c.eax = c.eax + 0x9477A0u;  // 00295F54 add eax, 0x9477A0
    // 00295F59 lea esp, [esp] (filler)
loc_00295F60:
    if (R32(c.eax) == 0x0u) goto loc_00295F83;  // 00295F63 jz 0x00295F83
    c.ecx = c.ecx + 1u;  // 00295F65 inc ecx
    c.eax = c.eax + 0x120u;  // 00295F66 add eax, 0x120
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00295F60;  // 00295F6D jl 0x00295F60
loc_00295F6F:
    Push(c, 0x8380D4u);  // 00295F6F push 0x8380D4
    Push(c, 0x1u);  // 00295F74 push 0x01
    CallAt(c, 0x002938F0, 0x00295F7B);  // 00295F76 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 00295F7B add esp, 0x08
    c.eax = c.eax | 0xFFFFFFFFu;  // 00295F7E or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 00295F81 pop esi
    return Ret(c);  // 00295F82 ret
loc_00295F83:
    c.eax = c.ecx + c.esi * 1;  // 00295F83 lea eax, [ecx+esi*1]
    c.esi = Pop(c);  // 00295F86 pop esi
    return Ret(c);  // 00295F87 ret
}

// Com_HasDedicated (00296040): 1 when 0x95F578 is set, else 0
void Com_HasDedicated(X86Context& c) {
    c.ecx = R32(0x95F578u);  // 00296040 mov ecx, [0x0095F578]
    c.eax = 0u;  // 00296046 xor eax, eax
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);  // 0029604A setnz al
    return Ret(c);  // 0029604D ret
}

// Com_EmptyUnused_296761 (00296761)
void Com_EmptyUnused_296761(X86Context& c) {
    return Ret(c);  // 00296761 ret
}

// Com_EmptyStub_296770 (00296770): does nothing
void Com_EmptyStub_296770(X86Context& c) {
    return Ret(c);  // 00296770 ret
}

// Mem_InstallHooks (002968F0): the six allocator hooks written into the table at esi and installed
// (Mem_SetAllocatorHooks) (in: ESI)
void Mem_InstallHooks(X86Context& c) {
    Push(c, c.esi);  // 002968F0 push esi
    W32(c.esi, 0x293080u);  // 002968F1 mov dword ptr [esi], 0x293080
    W32(c.esi + 0x4u, 0x2968E0u);  // 002968F7 mov dword ptr [esi+0x04], 0x2968E0
    W32(c.esi + 0x8u, 0x296760u);  // 002968FE mov dword ptr [esi+0x08], 0x296760
    W32(c.esi + 0xCu, 0x296770u);  // 00296905 mov dword ptr [esi+0x0C], 0x296770
    W32(c.esi + 0x10u, 0x296820u);  // 0029690C mov dword ptr [esi+0x10], 0x296820
    W32(c.esi + 0x14u, 0x296780u);  // 00296913 mov dword ptr [esi+0x14], 0x296780
    CallAt(c, 0x000938F0, 0x0029691F);  // 0029691A call 0x000938F0
    c.esp = c.esp + 0x4u;  // 0029691F add esp, 0x04
    c.eax = c.esi;  // 00296922 mov eax, esi
    return Ret(c);  // 00296924 ret
}

// Com_RunAndTimeServerPacket (002A2510): (from address in ESI; msg on the stack): SV_PacketEvent(msg in EAX, the
// 5-word address by value), Sys_Milliseconds before and after while com_speeds is set (results unused).
void Com_RunAndTimeServerPacket(X86Context& c) {
    c.eax = R32(0x9403E8u);  // 002A2510 mov eax, [0x009403E8]
    c.ecx = R32(c.eax + 0x20u);  // 002A2515 mov ecx, [eax+0x20]
    if (c.ecx != 0) {  // 002A251A jz 0x002A2521
        CallAt(c, 0x002B1CA0, 0x002A2521);  // 002A251C call 0x002B1CA0
    }
    c.edx = R32(c.esi);  // 002A2521 mov edx, [esi]
    c.eax = R32(c.esi + 0x4u);  // 002A2523 mov eax, [esi+0x04]
    c.esp = c.esp - 0x14u;  // 002A2526 sub esp, 0x14
    c.ecx = c.esp;  // 002A2529 mov ecx, esp
    W32(c.ecx, c.edx);  // 002A252B mov [ecx], edx
    c.edx = R32(c.esi + 0x8u);  // 002A252D mov edx, [esi+0x08]
    W32(c.ecx + 0x4u, c.eax);  // 002A2530 mov [ecx+0x04], eax
    c.eax = R32(c.esi + 0xCu);  // 002A2533 mov eax, [esi+0x0C]
    W32(c.ecx + 0x8u, c.edx);  // 002A2536 mov [ecx+0x08], edx
    c.edx = R32(c.esi + 0x10u);  // 002A2539 mov edx, [esi+0x10]
    W32(c.ecx + 0xCu, c.eax);  // 002A253C mov [ecx+0x0C], eax
    c.eax = R32(c.esp + 0x18u);  // 002A253F mov eax, [esp+0x18]
    W32(c.ecx + 0x10u, c.edx);  // 002A2543 mov [ecx+0x10], edx
    CallAt(c, 0x002C9DE0, 0x002A254B);  // 002A2546 call 0x002C9DE0
    c.eax = R32(0x9403E8u);  // 002A254B mov eax, [0x009403E8]
    c.ecx = R32(c.eax + 0x20u);  // 002A2550 mov ecx, [eax+0x20]
    c.esp = c.esp + 0x14u;  // 002A2553 add esp, 0x14
    if (c.ecx != 0) {  // 002A2558 jz 0x002A255F
        return Jump(c, 0x002B1CA0);  // 002A255A jmp 0x002B1CA0
    }
    return Ret(c);  // 002A255F ret
}

// AnglesToAxis (002A2AF0)
// AnglesToAxis (the game's AngleVectors): forward, right and up from pitch, yaw and roll (degrees, made radians by
// 0x0083edd8 on the x87): forward {cp*cy, cp*sy, -sp}, right and up with the sign constant 0x0083eb34. The game keeps
// each angle in its second argument's slot (arg2 here: the address of that slot) and the sines of pitch and roll in
// its argument slots; eax, ecx, edx and xmm0 to xmm7 end as the game leaves them (ecx is a local's address: entry
// esp - 4)
void AnglesToAxis(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 002A2AF0 sub esp, 0x10
    Push(c, c.ebx);  // 002A2AF3 push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 002A2AF4 mov ebx, [esp+0x1C]
    Push(c, c.ebp);  // 002A2AF8 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 002A2AF9 mov ebp, [esp+0x1C]
    x87_push(c, double(F(c.ebp + 0x4u)));  // 002A2AFD fld [ebp+0x04]
    c.ecx = c.esp + 0xCu;  // 002A2B00 lea ecx, [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2B04 fmul [0x0083EDD8]
    FstpF(c, c.esp + 0x20u);  // 002A2B0A fstp [esp+0x20]
    c.eax = R32(c.esp + 0x20u);  // 002A2B0E mov eax, [esp+0x20]
    Push(c, c.eax);  // 002A2B12 push eax
    c.eax = c.esp + 0xCu;  // 002A2B13 lea eax, [esp+0x0C]
    CallAt(c, 0x000110F0, 0x002A2B1C);  // 002A2B17 call 0x000110F0
    x87_push(c, double(F(c.ebp)));  // 002A2B1C fld [ebp]
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2B1F fmul [0x0083EDD8]
    c.eax = c.esp + 0x20u;  // 002A2B25 lea eax, [esp+0x20]
    FstpF(c, c.esp + 0x24u);  // 002A2B29 fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 002A2B2D mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 002A2B31 push ecx
    c.ecx = c.esp + 0x18u;  // 002A2B32 lea ecx, [esp+0x18]
    CallAt(c, 0x000110F0, 0x002A2B3B);  // 002A2B36 call 0x000110F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002A2B3B movss xmm0, dword ptr [esp+0x18]
    c.xmm[1] = c.xmm[0];  // 002A2B41 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 002A2B44 mulss xmm0, [esp+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 002A2B4A mulss xmm1, [esp+0x14]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 002A2B50 movss [ebx+0x04], xmm0
    c.xmm[0] = X86Xmm{};  // 002A2B55 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 002A2B58 subss xmm0, [esp+0x24]
    W32(c.ebx, c.xmm[1].u[0]);  // 002A2B5E movss [ebx], xmm1
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 002A2B62 movss [ebx+0x08], xmm0
    x87_push(c, double(F(c.ebp + 0x8u)));  // 002A2B67 fld [ebp+0x08]
    { uint32_t ea = (uint32_t)(0x83EDD8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2B6A fmul [0x0083EDD8]
    c.ecx = c.esp + 0x1Cu;  // 002A2B70 lea ecx, [esp+0x1C]
    c.eax = c.esp + 0x28u;  // 002A2B74 lea eax, [esp+0x28]
    FstpF(c, c.esp + 0x28u);  // 002A2B78 fstp [esp+0x28]
    c.edx = R32(c.esp + 0x28u);  // 002A2B7C mov edx, [esp+0x28]
    Push(c, c.edx);  // 002A2B80 push edx
    CallAt(c, 0x000110F0, 0x002A2B86);  // 002A2B81 call 0x000110F0
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 002A2B86 movss xmm1, dword ptr [esp+0x2C]
    LoadSS(c, 6, R32(c.esp + 0x28u));  // 002A2B8C movss xmm6, dword ptr [esp+0x28]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 002A2B92 movss xmm2, dword ptr [esp+0x20]
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 002A2B98 movss xmm4, dword ptr [esp+0x14]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002A2B9E movss xmm3, dword ptr [esp+0x18]
    c.xmm[0] = c.xmm[1];  // 002A2BA4 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002A2BA7 mulss xmm0, xmm6
    c.xmm[7] = c.xmm[0];  // 002A2BAB movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 002A2BAE mulss xmm7, xmm3
    c.xmm[5] = c.xmm[2];  // 002A2BB2 movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 002A2BB5 mulss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[7].f[0];  // 002A2BB9 subss xmm5, xmm7
    LoadSS(c, 7, R32(0x83EB34u));  // 002A2BBD movss xmm7, dword ptr [0x0083EB34]
    W32(c.edi, c.xmm[5].u[0]);  // 002A2BC5 movss [edi], xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A2BC9 mulss xmm0, xmm4
    c.xmm[5] = c.xmm[2];  // 002A2BCD movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 002A2BD0 mulss xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[7].f[0]);  // 002A2BD4 mulss xmm5, xmm7
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[0].f[0];  // 002A2BD8 subss xmm5, xmm0
    W32(c.edi + 0x4u, c.xmm[5].u[0]);  // 002A2BDC movss [edi+0x04], xmm5
    LoadSS(c, 5, R32(c.esp + 0x1Cu));  // 002A2BE1 movss xmm5, dword ptr [esp+0x1C]
    c.xmm[0] = c.xmm[1];  // 002A2BE7 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002A2BEA mulss xmm0, xmm5
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002A2BEE mulss xmm0, xmm7
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002A2BF2 movss [edi+0x08], xmm0
    c.xmm[0] = c.xmm[2];  // 002A2BF7 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002A2BFA mulss xmm0, xmm6
    c.esp = c.esp + 0xCu;  // 002A2BFE add esp, 0x0C
    c.xmm[6] = c.xmm[0];  // 002A2C01 movaps xmm6, xmm0
    c.xmm[7] = c.xmm[1];  // 002A2C04 movaps xmm7, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 002A2C07 mulss xmm6, xmm3
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 002A2C0B mulss xmm7, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A2C0F mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A2C13 mulss xmm1, xmm3
    c.ebp = Pop(c);  // 002A2C17 pop ebp
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002A2C18 addss xmm6, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002A2C1C subss xmm0, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002A2C20 mulss xmm2, xmm5
    W32(c.esi, c.xmm[6].u[0]);  // 002A2C24 movss [esi], xmm6
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002A2C28 movss [esi+0x04], xmm0
    W32(c.esi + 0x8u, c.xmm[2].u[0]);  // 002A2C2D movss [esi+0x08], xmm2
    c.ebx = Pop(c);  // 002A2C32 pop ebx
    c.esp = c.esp + 0x10u;  // 002A2C33 add esp, 0x10
    return Ret(c);  // 002A2C36 ret
}

// Com_Quit_f (002A6DC0): Q3's Com_Quit_f without Sys_Quit (unless 0x00947b08): CL/SV/Com/FS shutdown.
void Com_Quit_f(X86Context& c) {
    c.ecx = R32(0x947B08u);  // 002A6DC0 mov ecx, [0x00947B08]
    c.eax = 0u;  // 002A6DC6 xor eax, eax
    if (c.ecx == c.eax) {  // 002A6DCA jnz 0x002A6DFF
        W32(0x93FC28u, R32(0x93FC28u) + 1u);  // 002A6DCC inc [0x0093FC28]
        if (R32(0x93FC28u) == 0) {  // 002A6DD2 jnz 0x002A6DDE
            W32(0x93FC28u, 0x1u);  // 002A6DD4 mov dword ptr [0x0093FC28], 0x01
        }
        W32(0x95F510u, c.eax);  // 002A6DDE mov [0x0095F510], eax
        W32(0x95F4ECu, c.eax);  // 002A6DE3 mov [0x0095F4EC], eax
        CallAt(c, 0x002F08E0, 0x002A6DED);  // 002A6DE8 call 0x002F08E0
        CallAt(c, 0x002D86B0, 0x002A6DF2);  // 002A6DED call 0x002D86B0
        CallAt(c, 0x0029C5B0, 0x002A6DF7);  // 002A6DF2 call 0x0029C5B0
        Push(c, 0x1u);  // 002A6DF7 push 0x01
        CallAt(c, 0x0029A5C0, 0x002A6DFE);  // 002A6DF9 call 0x0029A5C0
        c.ecx = Pop(c);  // 002A6DFE pop ecx
    }
    return Ret(c);  // 002A6DFF ret
}

// Com_NextServerId2 (002AC420): the server id 0x93FC28 raised (1 after a wrap to 0)
void Com_NextServerId2(X86Context& c) {
    W32(0x93FC28u, R32(0x93FC28u) + 1u);  // 002AC420 inc [0x0093FC28]
    if (R32(0x93FC28u) == 0) {  // 002AC426 jnz 0x002AC432
        W32(0x93FC28u, 0x1u);  // 002AC428 mov dword ptr [0x0093FC28], 0x01
    }
    return Ret(c);  // 002AC432 ret
}

// Com_EmptyUnused_2AC440 (002AC440)
void Com_EmptyUnused_2AC440(X86Context& c) {
    return Ret(c);  // 002AC440 ret
}

// Com_VersionString (002AC740): "%d %s %s" of 4504, the build date and time into 0x934C78, returned
void Com_VersionString(X86Context& c) {
    Push(c, 0x8353DCu);  // 002AC740 push 0x8353DC
    Push(c, 0x8353D0u);  // 002AC745 push 0x8353D0
    Push(c, 0x1198u);  // 002AC74A push 0x1198
    Push(c, 0x8353C4u);  // 002AC74F push 0x8353C4
    Push(c, 0x934C78u);  // 002AC754 push 0x934C78
    CallAt(c, 0x001EE901, 0x002AC75E);  // 002AC759 call 0x001EE901
    c.esp = c.esp + 0x14u;  // 002AC75E add esp, 0x14
    c.eax = 0x934C78u;  // 002AC761 mov eax, 0x934C78
    return Ret(c);  // 002AC766 ret
}

// Com_DupBlock_2B4960 (002B4960): eax bytes of the argument copied into a new block (Z_MallocDebug, line 0x88);
// returned (in: EAX)
void Com_DupBlock_2B4960(X86Context& c) {
    Push(c, c.esi);  // 002B4960 push esi
    Push(c, c.edi);  // 002B4961 push edi
    Push(c, 0x88u);  // 002B4962 push 0x88
    Push(c, 0x835354u);  // 002B4967 push 0x835354
    c.esi = c.eax;  // 002B496C mov esi, eax
    Push(c, 0x83534Cu);  // 002B496E push 0x83534C
    Push(c, c.esi);  // 002B4973 push esi
    CallAt(c, 0x00042C20, 0x002B4979);  // 002B4974 call 0x00042C20
    c.ecx = c.esi;  // 002B4979 mov ecx, esi
    c.esi = R32(c.esp + 0x1Cu);  // 002B497B mov esi, [esp+0x1C]
    c.edi = c.eax;  // 002B497F mov edi, eax
    c.eax = c.ecx;  // 002B4981 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 002B4983 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 002B4986 rep movsd
    c.ecx = c.eax;  // 002B4988 mov ecx, eax
    c.esp = c.esp + 0x10u;  // 002B498A add esp, 0x10
    c.ecx = c.ecx & 0x3u;  // 002B498D and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002B4990 rep movsb
    c.edi = Pop(c);  // 002B4992 pop edi
    c.esi = Pop(c);  // 002B4993 pop esi
    return Ret(c);  // 002B4994 ret
}

// Q_stricmpPtrs (002B5900): Q_stricmpn of the strings at eax and ecx (99999 characters), -1 when either is missing
// (in: EAX, ECX)
void Q_stricmpPtrs(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.eax);  // 002B5900 mov eax, [eax]
    ua = c.eax;
    c.ecx = R32(c.ecx);  // 002B5904 mov ecx, [ecx]
    if (ua == 0) goto loc_002B591C;  // 002B5906 jz 0x002B591C
    if (c.ecx == 0) goto loc_002B591C;  // 002B590A jz 0x002B591C
    Push(c, 0x1869Fu);  // 002B590C push 0x1869F
    Push(c, c.ecx);  // 002B5911 push ecx
    Push(c, c.eax);  // 002B5912 push eax
    CallAt(c, 0x000441C0, 0x002B5918);  // 002B5913 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B5918 add esp, 0x0C
    return Ret(c);  // 002B591B ret
loc_002B591C:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002B591C or eax, 0xFFFFFFFF
    return Ret(c);  // 002B591F ret
}

// Com_GetField20Plus74 (002B5FA0): bits 20..24 of 0x95FFE4 plus 0x74, 0x74 when bit 13 is set
void Com_GetField20Plus74(X86Context& c) {
    c.eax = R32(0x95FFE4u);  // 002B5FA0 mov eax, [0x0095FFE4]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {  // 002B5FA8 jz 0x002B5FB2
        c.eax = 0u;  // 002B5FAA xor eax, eax
        c.eax = 0x74u;  // 002B5FAC mov eax, 0x74
        return Ret(c);  // 002B5FB1 ret
    }
    c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 002B5FB2 sar eax, 0x14
    c.eax = c.eax & 0x1Fu;  // 002B5FB5 and eax, 0x1F
    c.eax = c.eax + 0x74u;  // 002B5FB8 add eax, 0x74
    return Ret(c);  // 002B5FBB ret
}

// Com_Thunk_2C00B0 (002C5130): a jump to 0x2C00B0
void Com_Thunk_2C00B0(X86Context& c) {
    return Jump(c, 0x002C00B0);  // 002C5130 jmp 0x002C00B0
}

// Loc_FindEntryValue (002C5260): a localisation entry's value found by name (in: EDX, ECX)
void Loc_FindEntryValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;  // 002C5260 sub esp, 0x20
    Push(c, c.ebx);  // 002C5263 push ebx
    Push(c, c.esi);  // 002C5264 push esi
    c.ebx = 0u;  // 002C5265 xor ebx, ebx
    c.eax = c.edx;  // 002C5267 mov eax, edx
    Push(c, c.edi);  // 002C5269 push edi
    W32(c.esp + 0x28u, 0xFu);  // 002C526A mov dword ptr [esp+0x28], 0x0F
    W32(c.esp + 0x24u, c.ebx);  // 002C5272 mov [esp+0x24], ebx
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 002C5276 mov byte ptr [esp+0x14], bl
    c.esi = c.eax + 0x1u;  // 002C527A lea esi, [eax+0x01]
    // 002C527D lea ecx, [ecx] (filler)
loc_002C5280:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5280 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C5282 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5280;  // 002C5285 jnz 0x002C5280
    c.eax = c.eax - c.esi;  // 002C5287 sub eax, esi
    Push(c, c.eax);  // 002C5289 push eax
    Push(c, c.edx);  // 002C528A push edx
    c.ecx = c.esp + 0x18u;  // 002C528B lea ecx, [esp+0x18]
    CallAt(c, 0x00015920, 0x002C5294);  // 002C528F call 0x00015920
    c.esi = c.esp + 0x10u;  // 002C5294 lea esi, [esp+0x10]
    c.ebx = c.esp + 0xCu;  // 002C5298 lea ebx, [esp+0x0C]
    c.edi = 0x95FEE8u;  // 002C529C mov edi, 0x95FEE8
    CallAt(c, 0x0001F2E0, 0x002C52A6);  // 002C52A1 call 0x0001F2E0
    ua = R32(c.esp + 0x28u); ub = 0x10u;
    c.edi = Pop(c);  // 002C52AB pop edi
    c.esi = Pop(c);  // 002C52AC pop esi
    c.ebx = Pop(c);  // 002C52AD pop ebx
    if (ua >= ub) {  // 002C52AE jb 0x002C52BD
        c.eax = R32(c.esp + 0x8u);  // 002C52B0 mov eax, [esp+0x08]
        Push(c, c.eax);  // 002C52B4 push eax
        CallAt(c, 0x000428D0, 0x002C52BA);  // 002C52B5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002C52BA add esp, 0x04
    }
    c.eax = R32(c.esp);  // 002C52BD mov eax, [esp]
    if (c.eax != R32(0x95FEECu)) {  // 002C52C6 jz 0x002C52CF
        c.eax = R32(c.eax + 0x60u);  // 002C52C8 mov eax, [eax+0x60]
        c.esp = c.esp + 0x20u;  // 002C52CB add esp, 0x20
        return Ret(c);  // 002C52CE ret
    }
    c.eax = 0u;  // 002C52CF xor eax, eax
    c.esp = c.esp + 0x20u;  // 002C52D1 add esp, 0x20
    return Ret(c);  // 002C52D4 ret
}

// Loc_FindScopedEntryValue (002C52E0): (name in EAX, prefix in ECX): Loc_FindEntryValue of "prefix_name".
void Loc_FindScopedEntryValue(X86Context& c) {
    c.esp = c.esp - 0x100u;  // 002C52E0 sub esp, 0x100
    Push(c, c.eax);  // 002C52E6 push eax
    Push(c, c.ecx);  // 002C52E7 push ecx
    c.edx = c.esp + 0x8u;  // 002C52E8 lea edx, [esp+0x08]
    Push(c, 0x82D7D0u);  // 002C52EC push 0x82D7D0
    Push(c, c.edx);  // 002C52F1 push edx
    CallAt(c, 0x001EE901, 0x002C52F7);  // 002C52F2 call 0x001EE901
    c.edx = c.esp + 0x10u;  // 002C52F7 lea edx, [esp+0x10]
    CallAt(c, 0x002C5260, 0x002C5300);  // 002C52FB call 0x002C5260
    c.esp = c.esp + 0x110u;  // 002C5300 add esp, 0x110
    return Ret(c);  // 002C5306 ret
}

// Loc_FindStringEntry (002C5310): a localisation string entry found by name (in: EDX, ECX)
void Loc_FindStringEntry(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 002C5310 sub esp, 0x20
    Push(c, c.ebx);  // 002C5313 push ebx
    Push(c, c.esi);  // 002C5314 push esi
    c.ebx = 0u;  // 002C5315 xor ebx, ebx
    c.eax = c.edx;  // 002C5317 mov eax, edx
    Push(c, c.edi);  // 002C5319 push edi
    W32(c.esp + 0x28u, 0xFu);  // 002C531A mov dword ptr [esp+0x28], 0x0F
    W32(c.esp + 0x24u, c.ebx);  // 002C5322 mov [esp+0x24], ebx
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 002C5326 mov byte ptr [esp+0x14], bl
    c.esi = c.eax + 0x1u;  // 002C532A lea esi, [eax+0x01]
    // 002C532D lea ecx, [ecx] (filler)
loc_002C5330:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5330 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C5332 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5330;  // 002C5335 jnz 0x002C5330
    c.eax = c.eax - c.esi;  // 002C5337 sub eax, esi
    Push(c, c.eax);  // 002C5339 push eax
    Push(c, c.edx);  // 002C533A push edx
    c.ecx = c.esp + 0x18u;  // 002C533B lea ecx, [esp+0x18]
    CallAt(c, 0x00015920, 0x002C5344);  // 002C533F call 0x00015920
    c.esi = c.esp + 0x10u;  // 002C5344 lea esi, [esp+0x10]
    c.ebx = c.esp + 0xCu;  // 002C5348 lea ebx, [esp+0x0C]
    c.edi = 0x95FEE8u;  // 002C534C mov edi, 0x95FEE8
    CallAt(c, 0x0001F2E0, 0x002C5356);  // 002C5351 call 0x0001F2E0
    c.eax = R32(c.esp + 0x28u);  // 002C5356 mov eax, [esp+0x28]
    c.esi = 0x10u;  // 002C535A mov esi, 0x10
    if (c.eax >= c.esi) {  // 002C5361 jb 0x002C5370
        c.eax = R32(c.esp + 0x14u);  // 002C5363 mov eax, [esp+0x14]
        Push(c, c.eax);  // 002C5367 push eax
        CallAt(c, 0x000428D0, 0x002C536D);  // 002C5368 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002C536D add esp, 0x04
    }
    c.eax = R32(c.esp + 0xCu);  // 002C5370 mov eax, [esp+0x0C]
    if (c.eax == R32(0x95FEECu)) goto loc_002C53C0;  // 002C537A jz 0x002C53C0
    c.ecx = R32(c.esp + 0x30u);  // 002C537C mov ecx, [esp+0x30]
    if (c.ecx == 0) goto loc_002C53A7;  // 002C5382 jz 0x002C53A7
    c.ecx = R32(0x95FEF4u);  // 002C5384 mov ecx, [0x0095FEF4]
    if (c.ecx == 0) goto loc_002C53A7;  // 002C538C jz 0x002C53A7
    if (R32(c.eax + 0x5Cu) >= c.esi) {  // 002C5391 jb 0x002C539D
        c.eax = R32(c.eax + 0x48u);  // 002C5393 mov eax, [eax+0x48]
        c.edi = Pop(c);  // 002C5396 pop edi
        c.esi = Pop(c);  // 002C5397 pop esi
        c.ebx = Pop(c);  // 002C5398 pop ebx
        c.esp = c.esp + 0x20u;  // 002C5399 add esp, 0x20
        return Ret(c);  // 002C539C ret
    }
    c.edi = Pop(c);  // 002C539D pop edi
    c.esi = Pop(c);  // 002C539E pop esi
    c.eax = c.eax + 0x48u;  // 002C539F add eax, 0x48
    c.ebx = Pop(c);  // 002C53A2 pop ebx
    c.esp = c.esp + 0x20u;  // 002C53A3 add esp, 0x20
    return Ret(c);  // 002C53A6 ret
loc_002C53A7:
    if (R32(c.eax + 0x40u) >= c.esi) {  // 002C53AA jb 0x002C53B6
        c.eax = R32(c.eax + 0x2Cu);  // 002C53AC mov eax, [eax+0x2C]
        c.edi = Pop(c);  // 002C53AF pop edi
        c.esi = Pop(c);  // 002C53B0 pop esi
        c.ebx = Pop(c);  // 002C53B1 pop ebx
        c.esp = c.esp + 0x20u;  // 002C53B2 add esp, 0x20
        return Ret(c);  // 002C53B5 ret
    }
    c.edi = Pop(c);  // 002C53B6 pop edi
    c.esi = Pop(c);  // 002C53B7 pop esi
    c.eax = c.eax + 0x2Cu;  // 002C53B8 add eax, 0x2C
    c.ebx = Pop(c);  // 002C53BB pop ebx
    c.esp = c.esp + 0x20u;  // 002C53BC add esp, 0x20
    return Ret(c);  // 002C53BF ret
loc_002C53C0:
    c.edi = Pop(c);  // 002C53C0 pop edi
    c.esi = Pop(c);  // 002C53C1 pop esi
    c.eax = 0u;  // 002C53C2 xor eax, eax
    c.ebx = Pop(c);  // 002C53C4 pop ebx
    c.esp = c.esp + 0x20u;  // 002C53C5 add esp, 0x20
    return Ret(c);  // 002C53C8 ret
}

// Loc_FindScopedStringEntry (002C53D0): (name in EAX, prefix in ECX): Loc_FindStringEntry of "prefix_name".
void Loc_FindScopedStringEntry(X86Context& c) {
    c.esp = c.esp - 0x100u;  // 002C53D0 sub esp, 0x100
    Push(c, c.eax);  // 002C53D6 push eax
    Push(c, c.ecx);  // 002C53D7 push ecx
    c.edx = c.esp + 0x8u;  // 002C53D8 lea edx, [esp+0x08]
    Push(c, 0x82D7D0u);  // 002C53DC push 0x82D7D0
    Push(c, c.edx);  // 002C53E1 push edx
    CallAt(c, 0x001EE901, 0x002C53E7);  // 002C53E2 call 0x001EE901
    c.eax = R32(c.esp + 0x114u);  // 002C53E7 mov eax, [esp+0x114]
    Push(c, c.eax);  // 002C53EE push eax
    c.edx = c.esp + 0x14u;  // 002C53EF lea edx, [esp+0x14]
    CallAt(c, 0x002C5310, 0x002C53F8);  // 002C53F3 call 0x002C5310
    c.esp = c.esp + 0x114u;  // 002C53F8 add esp, 0x114
    return Ret(c);  // 002C53FE ret
}

// Loc_AddStringEntry (002C5400): a localisation string entry added (in: ECX)
void Loc_AddStringEntry(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 002C5400 sub esp, 0x1C
    Push(c, c.ebp);  // 002C5403 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 002C5404 mov ebp, [esp+0x28]
    Push(c, c.esi);  // 002C5408 push esi
    Push(c, c.edi);  // 002C5409 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 002C540A mov edi, [esp+0x2C]
    if (R32(c.edi + 0x54u) >= 0x10u) {  // 002C5412 jb 0x002C5419
        c.eax = R32(c.edi + 0x40u);  // 002C5414 mov eax, [edi+0x40]
        goto loc_002C541C;  // 002C5417 jmp 0x002C541C
    }
    c.eax = c.edi + 0x40u;  // 002C5419 lea eax, [edi+0x40]
loc_002C541C:
    Push(c, c.ebx);  // 002C541C push ebx
    Push(c, c.ecx);  // 002C541D push ecx
    Push(c, c.eax);  // 002C541E push eax
    Push(c, 0x82D7D0u);  // 002C541F push 0x82D7D0
    CallAt(c, 0x002A93D0, 0x002C5429);  // 002C5424 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002C5429 add esp, 0x0C
    c.ebx = 0u;  // 002C542C xor ebx, ebx
    c.ecx = c.eax;  // 002C542E mov ecx, eax
    W32(c.esp + 0x28u, 0xFu);  // 002C5430 mov dword ptr [esp+0x28], 0x0F
    W32(c.esp + 0x24u, c.ebx);  // 002C5438 mov [esp+0x24], ebx
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 002C543C mov byte ptr [esp+0x14], bl
    c.esi = c.ecx + 0x1u;  // 002C5440 lea esi, [ecx+0x01]
loc_002C5443:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002C5443 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002C5445 inc ecx
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5443;  // 002C5448 jnz 0x002C5443
    c.ecx = c.ecx - c.esi;  // 002C544A sub ecx, esi
    Push(c, c.ecx);  // 002C544C push ecx
    Push(c, c.eax);  // 002C544D push eax
    c.ecx = c.esp + 0x18u;  // 002C544E lea ecx, [esp+0x18]
    CallAt(c, 0x00015920, 0x002C5457);  // 002C5452 call 0x00015920
    c.edi = c.edi + 0x78u;  // 002C5457 add edi, 0x78
    c.esi = c.esp + 0x10u;  // 002C545A lea esi, [esp+0x10]
    c.ebx = c.esp + 0x34u;  // 002C545E lea ebx, [esp+0x34]
    CallAt(c, 0x0001F2E0, 0x002C5467);  // 002C5462 call 0x0001F2E0
    ua = R32(c.esp + 0x28u); ub = 0x10u;
    c.ebx = Pop(c);  // 002C546C pop ebx
    if (ua >= ub) {  // 002C546D jb 0x002C547C
        c.edx = R32(c.esp + 0x10u);  // 002C546F mov edx, [esp+0x10]
        Push(c, c.edx);  // 002C5473 push edx
        CallAt(c, 0x000428D0, 0x002C5479);  // 002C5474 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002C5479 add esp, 0x04
    }
    c.edi = R32(c.esp + 0x2Cu);  // 002C547C mov edi, [esp+0x2C]
    c.esi = R32(c.esp + 0x30u);  // 002C5480 mov esi, [esp+0x30]
    if (c.esi == R32(c.edi + 0x7Cu)) goto loc_002C5583;  // 002C5487 jz 0x002C5583
    c.eax = R32(c.esp + 0x34u);  // 002C548D mov eax, [esp+0x34]
    c.esi = c.esi + 0x28u;  // 002C5491 add esi, 0x28
    if (c.eax != 0) goto loc_002C550B;  // 002C5496 jnz 0x002C550B
    c.eax = R32(c.edi + 0x74u);  // 002C5498 mov eax, [edi+0x74]
    if (c.eax != 0) goto loc_002C550B;  // 002C549D jnz 0x002C550B
    Push(c, 0x833278u);  // 002C549F push 0x833278
    Push(c, c.ebp);  // 002C54A4 push ebp
    CallAt(c, 0x001F1443, 0x002C54AA);  // 002C54A5 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002C54AA add esp, 0x08
    if (c.eax == 0) {  // 002C54AF jnz 0x002C54FA
        Push(c, 0xFFFFFFFFu);  // 002C54B1 push 0xFFFFFFFF
        Push(c, c.eax);  // 002C54B3 push eax
        c.eax = c.edi + 0x20u;  // 002C54B4 lea eax, [edi+0x20]
        Push(c, c.eax);  // 002C54B7 push eax
        c.ecx = c.esi;  // 002C54B8 mov ecx, esi
        CallAt(c, 0x00014CE0, 0x002C54BF);  // 002C54BA call 0x00014CE0
        c.eax = R32(c.edi + 0x84u);  // 002C54BF mov eax, [edi+0x84]
        if (c.eax == 0) goto loc_002C5583;  // 002C54C7 jz 0x002C5583
        c.esi = c.esi + 0x1Cu;  // 002C54CD add esi, 0x1C
        Push(c, c.esi);  // 002C54D0 push esi
        c.edx = 0x833284u;  // 002C54D1 mov edx, 0x833284
        CallAt(c, 0x0001EDD0, 0x002C54DB);  // 002C54D6 call 0x0001EDD0
        Push(c, c.esi);  // 002C54DB push esi
        c.ecx = 0x833278u;  // 002C54DC mov ecx, 0x833278
        CallAt(c, 0x0001EDF0, 0x002C54E6);  // 002C54E1 call 0x0001EDF0
        Push(c, c.esi);  // 002C54E6 push esi
        c.ecx = 0x833280u;  // 002C54E7 mov ecx, 0x833280
        CallAt(c, 0x0001EDF0, 0x002C54F1);  // 002C54EC call 0x0001EDF0
        c.edi = Pop(c);  // 002C54F1 pop edi
        c.esi = Pop(c);  // 002C54F2 pop esi
        c.ebp = Pop(c);  // 002C54F3 pop ebp
        c.esp = c.esp + 0x1Cu;  // 002C54F4 add esp, 0x1C
        return Ret(c, 0xC);  // 002C54F7 ret 0x0C
    }
    Push(c, c.esi);  // 002C54FA push esi
    c.edx = c.ebp;  // 002C54FB mov edx, ebp
    CallAt(c, 0x0001EDD0, 0x002C5502);  // 002C54FD call 0x0001EDD0
    c.edi = Pop(c);  // 002C5502 pop edi
    c.esi = Pop(c);  // 002C5503 pop esi
    c.ebp = Pop(c);  // 002C5504 pop ebp
    c.esp = c.esp + 0x1Cu;  // 002C5505 add esp, 0x1C
    return Ret(c, 0xC);  // 002C5508 ret 0x0C
loc_002C550B:
    c.eax = c.ebp;  // 002C550B mov eax, ebp
    c.edx = c.eax + 0x1u;  // 002C550D lea edx, [eax+0x01]
loc_002C5510:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5510 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C5512 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C5510;  // 002C5515 jnz 0x002C5510
    c.eax = c.eax - c.edx;  // 002C5517 sub eax, edx
    Push(c, c.eax);  // 002C5519 push eax
    Push(c, c.ebp);  // 002C551A push ebp
    c.ecx = c.esi;  // 002C551B mov ecx, esi
    CallAt(c, 0x00015920, 0x002C5522);  // 002C551D call 0x00015920
    c.eax = R32(c.edi + 0x84u);  // 002C5522 mov eax, [edi+0x84]
    if (c.eax == 0) goto loc_002C5565;  // 002C552A jz 0x002C5565
    c.esi = c.esi + 0x1Cu;  // 002C552C add esi, 0x1C
    Push(c, 0x1u);  // 002C552F push 0x01
    Push(c, 0x833284u);  // 002C5531 push 0x833284
    c.ecx = c.esi;  // 002C5536 mov ecx, esi
    CallAt(c, 0x00015920, 0x002C553D);  // 002C5538 call 0x00015920
    c.eax = c.ebp;  // 002C553D mov eax, ebp
    c.edx = c.eax + 0x1u;  // 002C553F lea edx, [eax+0x01]
loc_002C5542:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5542 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C5544 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C5542;  // 002C5547 jnz 0x002C5542
    c.eax = c.eax - c.edx;  // 002C5549 sub eax, edx
    c.ecx = c.ebp;  // 002C554B mov ecx, ebp
    c.edx = c.esi;  // 002C554D mov edx, esi
    CallAt(c, 0x00020890, 0x002C5554);  // 002C554F call 0x00020890
    c.eax = 0x1u;  // 002C5554 mov eax, 0x01
    c.ecx = 0x833280u;  // 002C5559 mov ecx, 0x833280
    c.edx = c.esi;  // 002C555E mov edx, esi
    CallAt(c, 0x00020890, 0x002C5565);  // 002C5560 call 0x00020890
loc_002C5565:
    c.eax = c.ebp;  // 002C5565 mov eax, ebp
    c.edx = c.eax + 0x1u;  // 002C5567 lea edx, [eax+0x01]
    // 002C556A lea ebx, [ebx] (filler)
loc_002C5570:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5570 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C5572 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C5570;  // 002C5575 jnz 0x002C5570
    c.eax = c.eax - c.edx;  // 002C5577 sub eax, edx
    Push(c, c.eax);  // 002C5579 push eax
    Push(c, c.ebp);  // 002C557A push ebp
    c.ecx = c.edi + 0x20u;  // 002C557B lea ecx, [edi+0x20]
    CallAt(c, 0x00015920, 0x002C5583);  // 002C557E call 0x00015920
loc_002C5583:
    c.edi = Pop(c);  // 002C5583 pop edi
    c.esi = Pop(c);  // 002C5584 pop esi
    c.ebp = Pop(c);  // 002C5585 pop ebp
    c.esp = c.esp + 0x1Cu;  // 002C5586 add esp, 0x1C
    return Ret(c, 0xC);  // 002C5589 ret 0x0C
}

// Loc_BeginReference (002C5590): a localisation reference started
void Loc_BeginReference(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x58u;  // 002C5590 sub esp, 0x58
    Push(c, c.ebx);  // 002C5593 push ebx
    Push(c, c.ebp);  // 002C5594 push ebp
    c.ebp = R32(c.esp + 0x64u);  // 002C5595 mov ebp, [esp+0x64]
    ua = R32(c.ebp + 0x54u); ub = 0x10u;
    Push(c, c.esi);  // 002C559D push esi
    if (ua >= ub) {  // 002C559E jb 0x002C55A5
        c.eax = R32(c.ebp + 0x40u);  // 002C55A0 mov eax, [ebp+0x40]
        goto loc_002C55A8;  // 002C55A3 jmp 0x002C55A8
    }
    c.eax = c.ebp + 0x40u;  // 002C55A5 lea eax, [ebp+0x40]
loc_002C55A8:
    c.ecx = R32(c.esp + 0x6Cu);  // 002C55A8 mov ecx, [esp+0x6C]
    Push(c, c.ecx);  // 002C55AC push ecx
    Push(c, c.eax);  // 002C55AD push eax
    Push(c, 0x82D7D0u);  // 002C55AE push 0x82D7D0
    CallAt(c, 0x002A93D0, 0x002C55B8);  // 002C55B3 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002C55B8 add esp, 0x0C
    c.ebx = 0u;  // 002C55BB xor ebx, ebx
    c.ecx = c.eax;  // 002C55BD mov ecx, eax
    W32(c.esp + 0x24u, 0xFu);  // 002C55BF mov dword ptr [esp+0x24], 0x0F
    W32(c.esp + 0x20u, c.ebx);  // 002C55C7 mov [esp+0x20], ebx
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 002C55CB mov byte ptr [esp+0x10], bl
    c.esi = c.ecx + 0x1u;  // 002C55CF lea esi, [ecx+0x01]
loc_002C55D2:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002C55D2 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002C55D4 inc ecx
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C55D2;  // 002C55D7 jnz 0x002C55D2
    Push(c, c.edi);  // 002C55D9 push edi
    c.ecx = c.ecx - c.esi;  // 002C55DA sub ecx, esi
    Push(c, c.ecx);  // 002C55DC push ecx
    Push(c, c.eax);  // 002C55DD push eax
    c.ecx = c.esp + 0x18u;  // 002C55DE lea ecx, [esp+0x18]
    CallAt(c, 0x00015920, 0x002C55E7);  // 002C55E2 call 0x00015920
    c.edi = c.ebp + 0x78u;  // 002C55E7 lea edi, [ebp+0x78]
    c.esi = c.esp + 0x10u;  // 002C55EA lea esi, [esp+0x10]
    c.ebx = c.esp + 0x6Cu;  // 002C55EE lea ebx, [esp+0x6C]
    CallAt(c, 0x0001F2E0, 0x002C55F7);  // 002C55F2 call 0x0001F2E0
    if (R32(c.esp + 0x28u) >= 0x10u) {  // 002C55FC jb 0x002C560B
        c.edx = R32(c.esp + 0x14u);  // 002C55FE mov edx, [esp+0x14]
        Push(c, c.edx);  // 002C5602 push edx
        CallAt(c, 0x000428D0, 0x002C5608);  // 002C5603 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002C5608 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x6Cu);  // 002C560B mov eax, [esp+0x6C]
    c.ecx = R32(c.ebp + 0x7Cu);  // 002C560F mov ecx, [ebp+0x7C]
    c.ebx = 0u;  // 002C5612 xor ebx, ebx
    if (c.eax != c.ecx) goto loc_002C56D3;  // 002C5616 jnz 0x002C56D3
    ua = R32(c.ebp + 0x54u); ub = 0x10u;
    c.esi = 0xFu;  // 002C5620 mov esi, 0x0F
    W32(c.esp + 0x44u, c.esi);  // 002C5625 mov [esp+0x44], esi
    W32(c.esp + 0x40u, c.ebx);  // 002C5629 mov [esp+0x40], ebx
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 002C562D mov byte ptr [esp+0x30], bl
    W32(c.esp + 0x60u, c.esi);  // 002C5631 mov [esp+0x60], esi
    W32(c.esp + 0x5Cu, c.ebx);  // 002C5635 mov [esp+0x5C], ebx
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 002C5639 mov byte ptr [esp+0x4C], bl
    W32(c.esp + 0x64u, c.ebx);  // 002C563D mov [esp+0x64], ebx
    if (ua >= ub) {  // 002C5641 jb 0x002C5648
        c.eax = R32(c.ebp + 0x40u);  // 002C5643 mov eax, [ebp+0x40]
        goto loc_002C564B;  // 002C5646 jmp 0x002C564B
    }
    c.eax = c.ebp + 0x40u;  // 002C5648 lea eax, [ebp+0x40]
loc_002C564B:
    c.ecx = R32(c.esp + 0x70u);  // 002C564B mov ecx, [esp+0x70]
    Push(c, c.ecx);  // 002C564F push ecx
    Push(c, c.eax);  // 002C5650 push eax
    Push(c, 0x82D7D0u);  // 002C5651 push 0x82D7D0
    CallAt(c, 0x002A93D0, 0x002C565B);  // 002C5656 call 0x002A93D0
    c.ecx = c.eax;  // 002C565B mov ecx, eax
    W32(c.esp + 0x34u, c.esi);  // 002C565D mov [esp+0x34], esi
    c.esp = c.esp + 0xCu;  // 002C5661 add esp, 0x0C
    W32(c.esp + 0x24u, c.ebx);  // 002C5664 mov [esp+0x24], ebx
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 002C5668 mov byte ptr [esp+0x14], bl
    c.esi = c.ecx + 0x1u;  // 002C566C lea esi, [ecx+0x01]
loc_002C5670:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002C5670 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002C5672 inc ecx
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C5670;  // 002C5675 jnz 0x002C5670
    c.ecx = c.ecx - c.esi;  // 002C5677 sub ecx, esi
    Push(c, c.ecx);  // 002C5679 push ecx
    Push(c, c.eax);  // 002C567A push eax
    c.ecx = c.esp + 0x18u;  // 002C567B lea ecx, [esp+0x18]
    CallAt(c, 0x00015920, 0x002C5684);  // 002C567F call 0x00015920
    Push(c, c.edi);  // 002C5684 push edi
    c.eax = c.esp + 0x14u;  // 002C5685 lea eax, [esp+0x14]
    CallAt(c, 0x0001F1F0, 0x002C568E);  // 002C5689 call 0x0001F1F0
    Push(c, 0xFFFFFFFFu);  // 002C568E push 0xFFFFFFFF
    c.esi = c.eax;  // 002C5690 mov esi, eax
    Push(c, c.ebx);  // 002C5692 push ebx
    c.edx = c.esp + 0x34u;  // 002C5693 lea edx, [esp+0x34]
    Push(c, c.edx);  // 002C5697 push edx
    c.ecx = c.esi;  // 002C5698 mov ecx, esi
    CallAt(c, 0x00014CE0, 0x002C569F);  // 002C569A call 0x00014CE0
    Push(c, 0xFFFFFFFFu);  // 002C569F push 0xFFFFFFFF
    Push(c, c.ebx);  // 002C56A1 push ebx
    c.eax = c.esp + 0x50u;  // 002C56A2 lea eax, [esp+0x50]
    Push(c, c.eax);  // 002C56A6 push eax
    c.ecx = c.esi + 0x1Cu;  // 002C56A7 lea ecx, [esi+0x1C]
    CallAt(c, 0x00014CE0, 0x002C56AF);  // 002C56AA call 0x00014CE0
    c.ecx = R32(c.esp + 0x64u);  // 002C56AF mov ecx, [esp+0x64]
    W32(c.esi + 0x38u, c.ecx);  // 002C56B3 mov [esi+0x38], ecx
    if (R32(c.esp + 0x28u) >= 0x10u) {  // 002C56BB jb 0x002C56CA
        c.edx = R32(c.esp + 0x14u);  // 002C56BD mov edx, [esp+0x14]
        Push(c, c.edx);  // 002C56C1 push edx
        CallAt(c, 0x000428D0, 0x002C56C7);  // 002C56C2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002C56C7 add esp, 0x04
    }
    c.esi = c.esp + 0x2Cu;  // 002C56CA lea esi, [esp+0x2C]
    CallAt(c, 0x0001DAF0, 0x002C56D3);  // 002C56CE call 0x0001DAF0
loc_002C56D3:
    c.esi = R32(c.esp + 0x70u);  // 002C56D3 mov esi, [esp+0x70]
    c.eax = c.esi;  // 002C56D7 mov eax, esi
    c.edx = c.eax + 0x1u;  // 002C56D9 lea edx, [eax+0x01]
    c.edi = Pop(c);  // 002C56DC pop edi
    // 002C56DD lea ecx, [ecx] (filler)
loc_002C56E0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C56E0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C56E2 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002C56E0;  // 002C56E5 jnz 0x002C56E0
    c.eax = c.eax - c.edx;  // 002C56E7 sub eax, edx
    Push(c, c.eax);  // 002C56E9 push eax
    Push(c, c.esi);  // 002C56EA push esi
    c.ecx = c.ebp + 0x4u;  // 002C56EB lea ecx, [ebp+0x04]
    CallAt(c, 0x00015920, 0x002C56F3);  // 002C56EE call 0x00015920
    c.esi = Pop(c);  // 002C56F3 pop esi
    c.ebp = Pop(c);  // 002C56F4 pop ebp
    c.ebx = Pop(c);  // 002C56F5 pop ebx
    c.esp = c.esp + 0x58u;  // 002C56F6 add esp, 0x58
    return Ret(c, 0x8);  // 002C56F9 ret 0x08
}

// Loc_ReplaceNewlineEscapes (002C5920): the "\n" escapes of a string replaced with new lines (in: EAX)
void Loc_ReplaceNewlineEscapes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002C5920 push esi
    c.esi = c.eax;  // 002C5921 mov esi, eax
    if ((uint32_t(R8(0x98BCF8u)) & 0x1u) == 0) {  // 002C592A jnz 0x002C5963
        c.edx = R32(0x98BCF8u);  // 002C592C mov edx, [0x0098BCF8]
        c.edx = c.edx | 0x1u;  // 002C5932 or edx, 0x01
        Push(c, 0x379960u);  // 002C5935 push 0x379960
        W32(0x98BCF8u, c.edx);  // 002C593A mov [0x0098BCF8], edx
        W32(0x98BCF4u, 0xFu);  // 002C5940 mov dword ptr [0x0098BCF4], 0x0F
        W32(0x98BCF0u, 0x0u);  // 002C594A mov dword ptr [0x0098BCF0], 0x00
        W8(0x98BCE0u, uint8_t(0x0u));  // 002C5954 mov byte ptr [0x0098BCE0], 0x00
        CallAt(c, 0x001EED36, 0x002C5960);  // 002C595B call 0x001EED36
        c.esp = c.esp + 0x4u;  // 002C5960 add esp, 0x04
    }
    c.eax = c.esi;  // 002C5963 mov eax, esi
    c.edx = c.eax + 0x1u;  // 002C5965 lea edx, [eax+0x01]
loc_002C5968:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C5968 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C596A inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C5968;  // 002C596D jnz 0x002C5968
    c.eax = c.eax - c.edx;  // 002C596F sub eax, edx
    Push(c, c.eax);  // 002C5971 push eax
    Push(c, c.esi);  // 002C5972 push esi
    c.ecx = 0x98BCDCu;  // 002C5973 mov ecx, 0x98BCDC
    CallAt(c, 0x00015920, 0x002C597D);  // 002C5978 call 0x00015920
    Push(c, 0x2u);  // 002C597D push 0x02
    Push(c, 0x82D278u);  // 002C597F push 0x82D278
    Push(c, 0x98BCDCu);  // 002C5984 push 0x98BCDC
    c.eax = 0u;  // 002C5989 xor eax, eax
    CallAt(c, 0x0001F950, 0x002C5990);  // 002C598B call 0x0001F950
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.esi = 0x10u;  // 002C5993 mov esi, 0x10
    if (ua == ub) goto loc_002C59DD;  // 002C5998 jz 0x002C59DD
    // 002C599A lea ebx, [ebx] (filler)
loc_002C59A0:
    ua = R32(0x98BCF4u); ub = c.esi;
    c.ecx = R32(0x98BCE0u);  // 002C59A6 mov ecx, [0x0098BCE0]
    if (ua < ub) {  // 002C59AC jnb 0x002C59B3
        c.ecx = 0x98BCE0u;  // 002C59AE mov ecx, 0x98BCE0
    }
    W8(c.ecx + c.eax * 1, uint8_t(0xAu));  // 002C59B3 mov byte ptr [ecx+eax*1], 0x0A
    Push(c, 0x1u);  // 002C59B7 push 0x01
    c.eax = c.eax + 1u;  // 002C59B9 inc eax
    Push(c, c.eax);  // 002C59BA push eax
    c.ecx = 0x98BCDCu;  // 002C59BB mov ecx, 0x98BCDC
    CallAt(c, 0x00015110, 0x002C59C5);  // 002C59C0 call 0x00015110
    Push(c, 0x2u);  // 002C59C5 push 0x02
    Push(c, 0x82D278u);  // 002C59C7 push 0x82D278
    Push(c, 0x98BCDCu);  // 002C59CC push 0x98BCDC
    c.eax = 0u;  // 002C59D1 xor eax, eax
    CallAt(c, 0x0001F950, 0x002C59D8);  // 002C59D3 call 0x0001F950
    if (c.eax != 0xFFFFFFFFu) goto loc_002C59A0;  // 002C59DB jnz 0x002C59A0
loc_002C59DD:
    ua = R32(0x98BCF4u); ub = c.esi;
    c.eax = R32(0x98BCE0u);  // 002C59E3 mov eax, [0x0098BCE0]
    c.esi = Pop(c);  // 002C59E8 pop esi
    if (ua < ub) {  // 002C59E9 jnb 0x002C59F0
        c.eax = 0x98BCE0u;  // 002C59EB mov eax, 0x98BCE0
    }
    return Ret(c);  // 002C59F0 ret
}

// Loc_GetStringIfSet (002C5B80): a localized string of eax (Loc_GetString) when localization is on (0x929B4C +0x20)
// and the string has at least two characters (in: EAX)
void Loc_GetStringIfSet(X86Context& c) {
    c.ecx = R32(0x929B4Cu);  // 002C5B80 mov ecx, [0x00929B4C]
    if (c.ecx == 0) goto loc_002C5BA6;  // 002C5B88 jz 0x002C5BA6
    c.edx = R32(c.ecx + 0x20u);  // 002C5B8A mov edx, [ecx+0x20]
    if (c.edx == 0) goto loc_002C5BA6;  // 002C5B8F jz 0x002C5BA6
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002C5BA6;  // 002C5B94 jz 0x002C5BA6
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 002C5B96 mov cl, byte ptr [eax+0x01]
    if ((c.ecx & 0xFF) == 0) goto loc_002C5BA6;  // 002C5B9B jz 0x002C5BA6
    Push(c, c.esi);  // 002C5B9D push esi
    c.esi = c.eax;  // 002C5B9E mov esi, eax
    CallAt(c, 0x0029D5F0, 0x002C5BA5);  // 002C5BA0 call 0x0029D5F0
    c.esi = Pop(c);  // 002C5BA5 pop esi
loc_002C5BA6:
    return Ret(c);  // 002C5BA6 ret
}

// Cmd_ExecuteServerString (002C6140)
// Cmd_ExecuteServerString (ebx the line): tokenized (0x2aa8b0); a command of the list at 0x929b04 named argv(0)
// (compared by 0x441c0 to 99999 characters) is moved to the list's front and its function run; a cvar of that name
// (0x299710) takes argv(1) as its value (Cvar_Set2) when there is one; otherwise the game (VM_Call 0x2a84e0, its
// console command, with the game VM 0x947704 loaded and 0x93f7f8) or, with the server running in state 2, the server
// game (0x95f50c, call 0x0c) may take it; anything else not starting with '-' or '+' goes to the server as a reliable
// command (0x2ab8d0: the whole line, or argv(0) alone) while 0x92bdf0 is set
void Cmd_ExecuteServerString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 002C6140 push 0x00
    c.eax = c.ebx;  // 002C6142 mov eax, ebx
    W32(0x927F50u, c.ebx);  // 002C6144 mov [0x00927F50], ebx
    CallAt(c, 0x002AA8B0, 0x002C614F);  // 002C614A call 0x002AA8B0
    c.eax = R32(0x934248u);  // 002C614F mov eax, [0x00934248]
    c.esp = c.esp + 0x4u;  // 002C6154 add esp, 0x04
    if (c.eax == 0) goto loc_002C62A3;  // 002C6159 jz 0x002C62A3
    c.eax = R32(0x929B04u);  // 002C615F mov eax, [0x00929B04]
    ua = c.eax;
    Push(c, c.esi);  // 002C6166 push esi
    Push(c, c.edi);  // 002C6167 push edi
    c.edi = 0x929B04u;  // 002C6168 mov edi, 0x929B04
    if (ua == 0) goto loc_002C619D;  // 002C616D jz 0x002C619D
loc_002C6170:
    c.ecx = R32(0x92DF90u);  // 002C6170 mov ecx, [0x0092DF90]
    ua = c.ecx;
    c.esi = R32(c.edi);  // 002C6178 mov esi, [edi]
    c.eax = R32(c.esi + 0x4u);  // 002C617A mov eax, [esi+0x04]
    if (ua == 0) goto loc_002C6196;  // 002C617D jz 0x002C6196
    if (c.eax == 0) goto loc_002C6196;  // 002C6181 jz 0x002C6196
    Push(c, 0x1869Fu);  // 002C6183 push 0x1869F
    Push(c, c.eax);  // 002C6188 push eax
    Push(c, c.ecx);  // 002C6189 push ecx
    CallAt(c, 0x000441C0, 0x002C618F);  // 002C618A call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002C618F add esp, 0x0C
    if (c.eax == 0) goto loc_002C61EA;  // 002C6194 jz 0x002C61EA
loc_002C6196:
    ua = R32(c.esi); ub = 0x0u;
    c.edi = c.esi;  // 002C6199 mov edi, esi
    if (ua != ub) goto loc_002C6170;  // 002C619B jnz 0x002C6170
loc_002C619D:
    c.eax = R32(0x934248u);  // 002C619D mov eax, [0x00934248]
    ua = c.eax;
    c.eax = 0x82DFEBu;  // 002C61A4 mov eax, 0x82DFEB
    if (int32_t(ua) != 0) {  // 002C61A9 jbe 0x002C61B0
        c.eax = R32(0x92DF90u);  // 002C61AB mov eax, [0x0092DF90]
    }
    Push(c, c.eax);  // 002C61B0 push eax
    CallAt(c, 0x00299710, 0x002C61B6);  // 002C61B1 call 0x00299710
    c.esp = c.esp + 0x4u;  // 002C61B6 add esp, 0x04
    if (c.eax == 0) goto loc_002C6208;  // 002C61BB jz 0x002C6208
    c.ecx = R32(0x934248u);  // 002C61BD mov ecx, [0x00934248]
    ua = c.ecx; ub = 0x1u;
    if (c.ecx == 0x1u) goto loc_002C62A1;  // 002C61C6 jz 0x002C62A1
    c.ecx = 0x82DFEBu;  // 002C61CC mov ecx, 0x82DFEB
    if (ua > ub) {  // 002C61D1 jbe 0x002C61D9
        c.ecx = R32(0x92DF94u);  // 002C61D3 mov ecx, [0x0092DF94]
    }
    c.edx = R32(c.eax);  // 002C61D9 mov edx, [eax]
    Push(c, 0x0u);  // 002C61DB push 0x00
    Push(c, c.ecx);  // 002C61DD push ecx
    Push(c, c.edx);  // 002C61DE push edx
    CallAt(c, 0x0029C030, 0x002C61E4);  // 002C61DF call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C61E4 add esp, 0x0C
    c.edi = Pop(c);  // 002C61E7 pop edi
    c.esi = Pop(c);  // 002C61E8 pop esi
    return Ret(c);  // 002C61E9 ret
loc_002C61EA:
    c.eax = R32(c.esi);  // 002C61EA mov eax, [esi]
    W32(c.edi, c.eax);  // 002C61EC mov [edi], eax
    c.ecx = R32(0x929B04u);  // 002C61EE mov ecx, [0x00929B04]
    W32(c.esi, c.ecx);  // 002C61F4 mov [esi], ecx
    W32(0x929B04u, c.esi);  // 002C61F6 mov [0x00929B04], esi
    c.esi = R32(c.esi + 0x8u);  // 002C61FC mov esi, [esi+0x08]
    if (c.esi == 0) goto loc_002C619D;  // 002C6201 jz 0x002C619D
    CallAt(c, c.esi, 0x002C6205);  // 002C6203 call esi
    c.edi = Pop(c);  // 002C6205 pop edi
    c.esi = Pop(c);  // 002C6206 pop esi
    return Ret(c);  // 002C6207 ret
loc_002C6208:
    c.eax = R32(0x947704u);  // 002C6208 mov eax, [0x00947704]
    if (c.eax == 0) goto loc_002C6230;  // 002C620F jz 0x002C6230
    c.ecx = R32(c.eax + 0x20u);  // 002C6211 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002C6230;  // 002C6216 jz 0x002C6230
    c.edx = R32(0x93F7F8u);  // 002C6218 mov edx, [0x0093F7F8]
    if (c.edx == 0) goto loc_002C6230;  // 002C6220 jz 0x002C6230
    Push(c, 0x2u);  // 002C6222 push 0x02
    CallAt(c, 0x002A84E0, 0x002C6229);  // 002C6224 call 0x002A84E0
    c.esp = c.esp + 0x4u;  // 002C6229 add esp, 0x04
    if (c.eax != 0) goto loc_002C62A1;  // 002C622E jnz 0x002C62A1
loc_002C6230:
    c.eax = R32(0x93FCF0u);  // 002C6230 mov eax, [0x0093FCF0]
    if (c.eax == 0) goto loc_002C625D;  // 002C6237 jz 0x002C625D
    c.ecx = R32(c.eax + 0x20u);  // 002C6239 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002C625D;  // 002C623E jz 0x002C625D
    if (R32(0x964CD4u) != 0x2u) goto loc_002C625D;  // 002C6247 jnz 0x002C625D
    c.edx = R32(0x95F50Cu);  // 002C6249 mov edx, [0x0095F50C]
    Push(c, 0xCu);  // 002C624F push 0x0C
    CallAt(c, 0x002A84E0, 0x002C6256);  // 002C6251 call 0x002A84E0
    c.esp = c.esp + 0x4u;  // 002C6256 add esp, 0x04
    if (c.eax != 0) goto loc_002C62A1;  // 002C625B jnz 0x002C62A1
loc_002C625D:
    c.ecx = R32(0x934248u);  // 002C625D mov ecx, [0x00934248]
    if (int32_t(c.ecx) == 0) {  // 002C6265 jnbe 0x002C626E
        c.eax = 0x82DFEBu;  // 002C6267 mov eax, 0x82DFEB
        goto loc_002C6278;  // 002C626C jmp 0x002C6278
    }
    c.eax = R32(0x92DF90u);  // 002C626E mov eax, [0x0092DF90]
    if (uint32_t(R8(c.eax)) == 0x2Du) goto loc_002C62A1;  // 002C6276 jz 0x002C62A1
loc_002C6278:
    c.edx = R32(0x92BDF0u);  // 002C6278 mov edx, [0x0092BDF0]
    if (c.edx == 0) goto loc_002C62A1;  // 002C6280 jz 0x002C62A1
    if (uint32_t(R8(c.eax)) == 0x2Bu) goto loc_002C62A1;  // 002C6285 jz 0x002C62A1
    if (int32_t(c.ecx) > int32_t(0x1u)) {  // 002C628A jle 0x002C6298
        Push(c, c.ebx);  // 002C628C push ebx
        CallAt(c, 0x002AB8D0, 0x002C6292);  // 002C628D call 0x002AB8D0
        c.esp = c.esp + 0x4u;  // 002C6292 add esp, 0x04
        c.edi = Pop(c);  // 002C6295 pop edi
        c.esi = Pop(c);  // 002C6296 pop esi
        return Ret(c);  // 002C6297 ret
    }
    Push(c, c.eax);  // 002C6298 push eax
    CallAt(c, 0x002AB8D0, 0x002C629E);  // 002C6299 call 0x002AB8D0
    c.esp = c.esp + 0x4u;  // 002C629E add esp, 0x04
loc_002C62A1:
    c.edi = Pop(c);  // 002C62A1 pop edi
    c.esi = Pop(c);  // 002C62A2 pop esi
loc_002C62A3:
    return Ret(c);  // 002C62A3 ret
}

// Cbuf_ExecuteServer (002C62B0)
// Cbuf_ExecuteServer: while the server command buffer (text 0x935328, size 0x935330) holds text and no wait is
// pending (0x929bfc, counted down by one instead), its next line is taken off and run by Cmd_ExecuteServerString;
// then the console's buffer runs (Cbuf_Execute)
void Cbuf_ExecuteServer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C62B0 push ebp
    c.ebp = c.esp;  // 002C62B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002C62B3 and esp, 0xFFFFFFF8
    c.eax = 0x1000u;  // 002C62B6 mov eax, 0x1000
    CallAt(c, 0x001F0FB0, 0x002C62C0);  // 002C62BB call 0x001F0FB0
    c.edx = R32(0x935330u);  // 002C62C0 mov edx, [0x00935330]
    ua = c.edx;
    Push(c, c.ebx);  // 002C62C8 push ebx
    Push(c, c.ebp);  // 002C62C9 push ebp
    Push(c, c.esi);  // 002C62CA push esi
    Push(c, c.edi);  // 002C62CB push edi
    if (ua == 0) goto loc_002C6386;  // 002C62CC jz 0x002C6386
loc_002C62D2:
    c.eax = R32(0x929BFCu);  // 002C62D2 mov eax, [0x00929BFC]
    if (c.eax != 0) goto loc_002C6380;  // 002C62D9 jnz 0x002C6380
    c.ebp = R32(0x935328u);  // 002C62DF mov ebp, [0x00935328]
    c.ebx = 0u;  // 002C62E5 xor ebx, ebx
    c.eax = 0u;  // 002C62E7 xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_002C631E;  // 002C62EB jle 0x002C631E
    // 002C62ED lea ecx, [ecx] (filler)
loc_002C62F0:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebp * 1)));  // 002C62F0 mov cl, byte ptr [eax+ebp*1]
    if ((c.ecx & 0xFF) == 0x22u) {  // 002C62F6 jnz 0x002C62F9
        c.ebx = c.ebx + 1u;  // 002C62F8 inc ebx
    }
    if (((c.ebx & 0xFF) & 0x1u) == 0) {  // 002C62FC jnz 0x002C6303
        if ((c.ecx & 0xFF) == 0x3Bu) goto loc_002C6312;  // 002C6301 jz 0x002C6312
    }
    if ((c.ecx & 0xFF) == 0xAu) goto loc_002C6312;  // 002C6306 jz 0x002C6312
    if ((c.ecx & 0xFF) == 0xDu) goto loc_002C6312;  // 002C630B jz 0x002C6312
    c.eax = c.eax + 1u;  // 002C630D inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002C62F0;  // 002C6310 jl 0x002C62F0
loc_002C6312:
    if (int32_t(c.eax) < int32_t(0xFFFu)) goto loc_002C631E;  // 002C6317 jl 0x002C631E
    c.eax = 0xFFFu;  // 002C6319 mov eax, 0xFFF
loc_002C631E:
    c.ecx = c.eax;  // 002C631E mov ecx, eax
    c.ebx = c.ecx;  // 002C6320 mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 002C6322 shr ecx, 0x02
    c.esi = c.ebp;  // 002C6325 mov esi, ebp
    c.edi = c.esp + 0x10u;  // 002C6327 lea edi, [esp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 002C632B rep movsd
    c.ecx = c.ebx;  // 002C632D mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 002C632F and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002C6332 rep movsb
    c.ecx = 0u;  // 002C6334 xor ecx, ecx
    ua = c.eax; ub = c.edx;
    W8(c.esp + c.eax * 1 + 0x10u, uint8_t((c.ecx & 0xFF)));  // 002C6338 mov byte ptr [esp+eax*1+0x10], cl
    if (ua == ub) {  // 002C633C jnz 0x002C6346
        W32(0x935330u, c.ecx);  // 002C633E mov [0x00935330], ecx
        goto loc_002C635C;  // 002C6344 jmp 0x002C635C
    }
    c.eax = c.eax + 1u;  // 002C6346 inc eax
    c.edx = c.edx - c.eax;  // 002C6347 sub edx, eax
    Push(c, c.edx);  // 002C6349 push edx
    c.eax = c.eax + c.ebp;  // 002C634A add eax, ebp
    Push(c, c.eax);  // 002C634C push eax
    Push(c, c.ebp);  // 002C634D push ebp
    W32(0x935330u, c.edx);  // 002C634E mov [0x00935330], edx
    CallAt(c, 0x001EF0C0, 0x002C6359);  // 002C6354 call 0x001EF0C0
    c.esp = c.esp + 0xCu;  // 002C6359 add esp, 0x0C
loc_002C635C:
    c.ebx = c.esp + 0x10u;  // 002C635C lea ebx, [esp+0x10]
    CallAt(c, 0x002C6140, 0x002C6365);  // 002C6360 call 0x002C6140
    c.edx = R32(0x935330u);  // 002C6365 mov edx, [0x00935330]
    if (c.edx != 0) goto loc_002C62D2;  // 002C636D jnz 0x002C62D2
    CallAt(c, 0x002BA750, 0x002C6378);  // 002C6373 call 0x002BA750
    c.edi = Pop(c);  // 002C6378 pop edi
    c.esi = Pop(c);  // 002C6379 pop esi
    c.ebp = Pop(c);  // 002C637A pop ebp
    c.ebx = Pop(c);  // 002C637B pop ebx
    c.esp = c.ebp;  // 002C637C mov esp, ebp
    c.ebp = Pop(c);  // 002C637E pop ebp
    return Ret(c);  // 002C637F ret
loc_002C6380:
    W32(0x929BFCu, R32(0x929BFCu) - 1u);  // 002C6380 dec [0x00929BFC]
loc_002C6386:
    CallAt(c, 0x002BA750, 0x002C638B);  // 002C6386 call 0x002BA750
    c.edi = Pop(c);  // 002C638B pop edi
    c.esi = Pop(c);  // 002C638C pop esi
    c.ebp = Pop(c);  // 002C638D pop ebp
    c.ebx = Pop(c);  // 002C638E pop ebx
    c.esp = c.ebp;  // 002C638F mov esp, ebp
    c.ebp = Pop(c);  // 002C6391 pop ebp
    return Ret(c);  // 002C6392 ret
}

// Cmd_AddMapCommands (002C7790): four commands added (Cmd_AddCommand: 0x83453C, 0x834534, 0x834528, 0x83451C)
void Cmd_AddMapCommands(X86Context& c) {
    Push(c, 0x2C1C20u);  // 002C7790 push 0x2C1C20
    Push(c, 0x83453Cu);  // 002C7795 push 0x83453C
    CallAt(c, 0x002BA5C0, 0x002C779F);  // 002C779A call 0x002BA5C0
    Push(c, 0x2C1DB0u);  // 002C779F push 0x2C1DB0
    Push(c, 0x834534u);  // 002C77A4 push 0x834534
    CallAt(c, 0x002BA5C0, 0x002C77AE);  // 002C77A9 call 0x002BA5C0
    Push(c, 0x2C1D60u);  // 002C77AE push 0x2C1D60
    Push(c, 0x834528u);  // 002C77B3 push 0x834528
    CallAt(c, 0x002BA5C0, 0x002C77BD);  // 002C77B8 call 0x002BA5C0
    Push(c, 0x2B3370u);  // 002C77BD push 0x2B3370
    Push(c, 0x83451Cu);  // 002C77C2 push 0x83451C
    CallAt(c, 0x002BA5C0, 0x002C77CC);  // 002C77C7 call 0x002BA5C0
    c.esp = c.esp + 0x20u;  // 002C77CC add esp, 0x20
    return Ret(c);  // 002C77CF ret
}

// Cvar_SetLoadingState (002C7E50): the cvar 0x8351CC set to 0x82E098 or 0x82E058 by the flags at 0x934180 and
// 0x934000
void Cvar_SetLoadingState(X86Context& c) {
    c.eax = R32(0x934180u);  // 002C7E50 mov eax, [0x00934180]
    if (c.eax != 0) goto loc_002C7E77;  // 002C7E57 jnz 0x002C7E77
    c.eax = R32(0x934000u);  // 002C7E59 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002C7E77;  // 002C7E60 jnz 0x002C7E77
    Push(c, 0x1u);  // 002C7E62 push 0x01
    Push(c, 0x82E098u);  // 002C7E64 push 0x82E098
    Push(c, 0x8351CCu);  // 002C7E69 push 0x8351CC
    CallAt(c, 0x0029C030, 0x002C7E73);  // 002C7E6E call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C7E73 add esp, 0x0C
    return Ret(c);  // 002C7E76 ret
loc_002C7E77:
    Push(c, 0x1u);  // 002C7E77 push 0x01
    Push(c, 0x82E058u);  // 002C7E79 push 0x82E058
    Push(c, 0x8351CCu);  // 002C7E7E push 0x8351CC
    CallAt(c, 0x0029C030, 0x002C7E88);  // 002C7E83 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C7E88 add esp, 0x0C
    return Ret(c);  // 002C7E8B ret
}

// Com_PrintLocalized (002C7E90): a localized message (Loc_GetString when on) printed on channel 7 or as an error
// (the run-on part follows) (in: EAX)
void Com_PrintLocalized(X86Context& c) {
    Push(c, c.esi);  // 002C7E90 push esi
    c.esi = c.eax;  // 002C7E91 mov esi, eax
    c.eax = R32(0x929B4Cu);  // 002C7E93 mov eax, [0x00929B4C]
    if (c.eax == 0) goto loc_002C7EB6;  // 002C7E9A jz 0x002C7EB6
    c.ecx = R32(c.eax + 0x20u);  // 002C7E9C mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002C7EB6;  // 002C7EA1 jz 0x002C7EB6
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002C7EB6;  // 002C7EA6 jz 0x002C7EB6
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002C7EA8 mov al, byte ptr [esi+0x01]
    if ((c.eax & 0xFF) == 0) goto loc_002C7EB6;  // 002C7EAD jz 0x002C7EB6
    CallAt(c, 0x0029D5F0, 0x002C7EB4);  // 002C7EAF call 0x0029D5F0
    goto loc_002C7EB8;  // 002C7EB4 jmp 0x002C7EB8
loc_002C7EB6:
    c.eax = c.esi;  // 002C7EB6 mov eax, esi
loc_002C7EB8:
    if (c.eax != 0) goto loc_002C7EF3;  // 002C7EBA jnz 0x002C7EF3
    c.eax = R32(0x93F804u);  // 002C7EBC mov eax, [0x0093F804]
    c.ecx = R32(c.eax + 0x20u);  // 002C7EC1 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002C7EF3;  // 002C7EC6 jz 0x002C7EF3
    c.ecx = R32(0x927B2Cu);  // 002C7EC8 mov ecx, [0x00927B2C]
    c.eax = R32(c.ecx + 0x20u);  // 002C7ECE mov eax, [ecx+0x20]
    if (c.eax != 0) {  // 002C7ED3 jz 0x002C7EE5
        Push(c, c.esi);  // 002C7ED5 push esi
        Push(c, 0x83527Cu);  // 002C7ED6 push 0x83527C
        Push(c, 0x7u);  // 002C7EDB push 0x07
        CallAt(c, 0x002938F0, 0x002C7EE2);  // 002C7EDD call 0x002938F0
        c.esp = c.esp + 0xCu;  // 002C7EE2 add esp, 0x0C
    }
    Push(c, c.esi);  // 002C7EE5 push esi
    Push(c, 0x835264u);  // 002C7EE6 push 0x835264
    CallAt(c, 0x002A93D0, 0x002C7EF0);  // 002C7EEB call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002C7EF0 add esp, 0x08
loc_002C7EF3:
    c.esi = Pop(c);  // 002C7EF3 pop esi
    return Ret(c);  // 002C7EF4 ret
}

// Think_ScriptLinked (002E74F0): think for script-linked entities: next think level_time + 1, G_GeneralLink while
// linked.
void Think_ScriptLinked(X86Context& c) {
    c.eax = R32(0x98540Cu);  // 002E74F0 mov eax, [0x0098540C]
    c.ecx = c.eax + 0x1u;  // 002E74F5 lea ecx, [eax+0x01]
    c.eax = R32(c.esp + 0x4u);  // 002E74F8 mov eax, [esp+0x04]
    W32(c.eax + 0x328u, c.ecx);  // 002E74FC mov [eax+0x328], ecx
    c.ecx = R32(c.eax + 0x3CCu);  // 002E7502 mov ecx, [eax+0x3CC]
    if (c.ecx != 0) {  // 002E750A jz 0x002E7511
        return Jump(c, 0x002E6490);  // 002E750C jmp 0x002E6490
    }
    return Ret(c);  // 002E7511 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002B00A0) { decomp::exact::Q_strcat(ctx); }
DECOMP_FUNC(002B00F0) { decomp::exact::Q_stricmp(ctx); }
DECOMP_FUNC(002B0250) { decomp::exact::COM_ParseExt(ctx); }
DECOMP_FUNC(002B1E50) { decomp::exact::Cmd_ArgsBuffer(ctx); }
DECOMP_FUNC(002B1EB0) { decomp::exact::Cmd_ExecuteRegisteredCommand(ctx); }
DECOMP_FUNC(002B86B0) { decomp::exact::Loc_PopSemicolonToken(ctx); }
DECOMP_FUNC(00024440) { decomp::exact::String_HashNoCase(ctx); }
DECOMP_FUNC(00042C20) { decomp::exact::Func_00042C20(ctx); }
DECOMP_FUNC(000441C0) { decomp::exact::Q_stricmpn(ctx); }
DECOMP_FUNC(000442E0) { decomp::exact::Q_strncpyLen(ctx); }
DECOMP_FUNC(000443E0) { decomp::exact::Q_strncpySubLen(ctx); }
DECOMP_FUNC(00235C20) { decomp::exact::Cmd_ScreenshotHigh_f(ctx); }
DECOMP_FUNC(00248830) { decomp::exact::Q_strcpy(ctx); }
DECOMP_FUNC(00248880) { decomp::exact::Q_EmptyUnused_248880(ctx); }
DECOMP_FUNC(00248890) { decomp::exact::Q_EmptyUnused_248890(ctx); }
DECOMP_FUNC(002488A0) { decomp::exact::Q_EmptyUnused_2488A0(ctx); }
DECOMP_FUNC(002488B0) { decomp::exact::Q_EmptyUnused_2488B0(ctx); }
DECOMP_FUNC(002516E0) { decomp::exact::Cmd_Fog_f(ctx); }
DECOMP_FUNC(0028CCE0) { decomp::exact::Cmd_EmptyUnused_28CCE0(ctx); }
DECOMP_FUNC(0028CD40) { decomp::exact::Cmd_PakRender_f(ctx); }
DECOMP_FUNC(0028D7C0) { decomp::exact::Z_FreeIfSet_28D7C0(ctx); }
DECOMP_FUNC(00295060) { decomp::exact::MatrixMultiply43To44(ctx); }
DECOMP_FUNC(00295E00) { decomp::exact::COM_GetExtension(ctx); }
DECOMP_FUNC(00295F30) { decomp::exact::FS_HandleForFile(ctx); }
DECOMP_FUNC(00296040) { decomp::exact::Com_HasDedicated(ctx); }
DECOMP_FUNC(00296761) { decomp::exact::Com_EmptyUnused_296761(ctx); }
DECOMP_FUNC(00296770) { decomp::exact::Com_EmptyStub_296770(ctx); }
DECOMP_FUNC(002968F0) { decomp::exact::Mem_InstallHooks(ctx); }
DECOMP_FUNC(002A2510) { decomp::exact::Com_RunAndTimeServerPacket(ctx); }
DECOMP_FUNC(002A2AF0) { decomp::exact::AnglesToAxis(ctx); }
DECOMP_FUNC(002A6DC0) { decomp::exact::Com_Quit_f(ctx); }
DECOMP_FUNC(002AC420) { decomp::exact::Com_NextServerId2(ctx); }
DECOMP_FUNC(002AC440) { decomp::exact::Com_EmptyUnused_2AC440(ctx); }
DECOMP_FUNC(002AC740) { decomp::exact::Com_VersionString(ctx); }
DECOMP_FUNC(002B4960) { decomp::exact::Com_DupBlock_2B4960(ctx); }
DECOMP_FUNC(002B5900) { decomp::exact::Q_stricmpPtrs(ctx); }
DECOMP_FUNC(002B5FA0) { decomp::exact::Com_GetField20Plus74(ctx); }
DECOMP_FUNC(002C5130) { decomp::exact::Com_Thunk_2C00B0(ctx); }
DECOMP_FUNC(002C5260) { decomp::exact::Loc_FindEntryValue(ctx); }
DECOMP_FUNC(002C52E0) { decomp::exact::Loc_FindScopedEntryValue(ctx); }
DECOMP_FUNC(002C5310) { decomp::exact::Loc_FindStringEntry(ctx); }
DECOMP_FUNC(002C53D0) { decomp::exact::Loc_FindScopedStringEntry(ctx); }
DECOMP_FUNC(002C5400) { decomp::exact::Loc_AddStringEntry(ctx); }
DECOMP_FUNC(002C5590) { decomp::exact::Loc_BeginReference(ctx); }
DECOMP_FUNC(002C5920) { decomp::exact::Loc_ReplaceNewlineEscapes(ctx); }
DECOMP_FUNC(002C5B80) { decomp::exact::Loc_GetStringIfSet(ctx); }
DECOMP_FUNC(002C6140) { decomp::exact::Cmd_ExecuteServerString(ctx); }
DECOMP_FUNC(002C62B0) { decomp::exact::Cbuf_ExecuteServer(ctx); }
DECOMP_FUNC(002C7790) { decomp::exact::Cmd_AddMapCommands(ctx); }
DECOMP_FUNC(002C7E50) { decomp::exact::Cvar_SetLoadingState(ctx); }
DECOMP_FUNC(002C7E90) { decomp::exact::Com_PrintLocalized(ctx); }
DECOMP_FUNC(002E74F0) { decomp::exact::Think_ScriptLinked(ctx); }
