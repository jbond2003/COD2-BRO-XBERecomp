// qcommon/unzip: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00056D50 (00056D50): not in the symbol list
void Func_00056D50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00056D50 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 00056D54 push ebx
    Push(c, 0x838080u);  // 00056D55 push 0x838080
    Push(c, c.eax);  // 00056D5A push eax
    CallAt(c, 0x001EFFB3, 0x00056D60);  // 00056D5B call 0x001EFFB3
    c.ebx = c.eax;  // 00056D60 mov ebx, eax
    c.esp = c.esp + 0x8u;  // 00056D62 add esp, 0x08
    if (c.ebx == 0) {  // 00056D67 jnz 0x00056D6B
        c.ebx = Pop(c);  // 00056D69 pop ebx
        return Ret(c);  // 00056D6A ret
    }
    Push(c, c.esi);  // 00056D6B push esi
    Push(c, c.edi);  // 00056D6C push edi
    Push(c, 0x80u);  // 00056D6D push 0x80
    CallAt(c, 0x001F0D14, 0x00056D77);  // 00056D72 call 0x001F0D14
    c.esi = R32(c.esp + 0x18u);  // 00056D77 mov esi, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00056D7B add esp, 0x04
    c.ecx = 0x20u;  // 00056D7E mov ecx, 0x20
    c.edi = c.eax;  // 00056D83 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00056D85 rep movsd
    c.edi = Pop(c);  // 00056D87 pop edi
    c.esi = Pop(c);  // 00056D88 pop esi
    W32(c.eax, c.ebx);  // 00056D89 mov [eax], ebx
    W32(c.eax + 0x7Cu, 0x0u);  // 00056D8B mov dword ptr [eax+0x7C], 0x00
    c.ebx = Pop(c);  // 00056D92 pop ebx
    return Ret(c);  // 00056D93 ret
}

// Func_000571D0 (000571D0): not in the symbol list
void Func_000571D0(X86Context& c) {
    c.eax = R32(c.esp + 0x20u);  // 000571D0 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 000571D4 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 000571D8 mov edx, [esp+0x18]
    Push(c, c.eax);  // 000571DC push eax
    c.eax = R32(c.esp + 0x18u);  // 000571DD mov eax, [esp+0x18]
    Push(c, c.ecx);  // 000571E1 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 000571E2 mov ecx, [esp+0x18]
    Push(c, c.edx);  // 000571E6 push edx
    c.edx = R32(c.esp + 0x18u);  // 000571E7 mov edx, [esp+0x18]
    Push(c, c.eax);  // 000571EB push eax
    c.eax = R32(c.esp + 0x18u);  // 000571EC mov eax, [esp+0x18]
    Push(c, c.ecx);  // 000571F0 push ecx
    Push(c, c.edx);  // 000571F1 push edx
    Push(c, 0x0u);  // 000571F2 push 0x00
    Push(c, c.eax);  // 000571F4 push eax
    c.eax = R32(c.esp + 0x24u);  // 000571F5 mov eax, [esp+0x24]
    CallAt(c, 0x00056E10, 0x000571FE);  // 000571F9 call 0x00056E10
    c.esp = c.esp + 0x20u;  // 000571FE add esp, 0x20
    return Ret(c);  // 00057201 ret
}

// Func_00057340 (00057340): not in the symbol list
void Func_00057340(X86Context& c) {
    bool below = false;
    c.esp = c.esp - 0x10Cu;  // 00057340 sub esp, 0x10C
    Push(c, c.edi);  // 00057346 push edi
    c.edi = R32(c.esp + 0x114u);  // 00057347 mov edi, [esp+0x114]
    if (c.edi == 0) {  // 00057350 jnz 0x0005735F
        c.eax = 0xFFFFFF9Au;  // 00057352 mov eax, 0xFFFFFF9A
        c.edi = Pop(c);  // 00057357 pop edi
        c.esp = c.esp + 0x10Cu;  // 00057358 add esp, 0x10C
        return Ret(c);  // 0005735E ret
    }
    Push(c, c.ebx);  // 0005735F push ebx
    c.ebx = R32(c.esp + 0x11Cu);  // 00057360 mov ebx, [esp+0x11C]
    c.eax = c.ebx;  // 00057367 mov eax, ebx
    c.edx = c.eax + 0x1u;  // 00057369 lea edx, [eax+0x01]
    // 0005736C lea esp, [esp] (filler)
loc_00057370:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00057370 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00057372 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00057370;  // 00057375 jnz 0x00057370
    c.eax = c.eax - c.edx;  // 00057377 sub eax, edx
    if (c.eax >= 0x100u) {  // 0005737E jb 0x0005738E
        c.ebx = Pop(c);  // 00057380 pop ebx
        c.eax = 0xFFFFFF9Au;  // 00057381 mov eax, 0xFFFFFF9A
        c.edi = Pop(c);  // 00057386 pop edi
        c.esp = c.esp + 0x10Cu;  // 00057387 add esp, 0x10C
        return Ret(c);  // 0005738D ret
    }
    c.eax = R32(c.edi + 0x18u);  // 0005738E mov eax, [edi+0x18]
    if (c.eax == 0) {  // 00057393 jnz 0x000573A3
        c.ebx = Pop(c);  // 00057395 pop ebx
        c.eax = 0xFFFFFF9Cu;  // 00057396 mov eax, 0xFFFFFF9C
        c.edi = Pop(c);  // 0005739B pop edi
        c.esp = c.esp + 0x10Cu;  // 0005739C add esp, 0x10C
        return Ret(c);  // 000573A2 ret
    }
    c.eax = R32(c.edi + 0x10u);  // 000573A3 mov eax, [edi+0x10]
    c.ecx = R32(c.edi + 0x14u);  // 000573A6 mov ecx, [edi+0x14]
    Push(c, c.ebp);  // 000573A9 push ebp
    Push(c, c.esi);  // 000573AA push esi
    Push(c, c.edi);  // 000573AB push edi
    W32(c.esp + 0x18u, c.eax);  // 000573AC mov [esp+0x18], eax
    W32(c.esp + 0x14u, c.ecx);  // 000573B0 mov [esp+0x14], ecx
    CallAt(c, 0x00057210, 0x000573B9);  // 000573B4 call 0x00057210
    c.esp = c.esp + 0x4u;  // 000573B9 add esp, 0x04
    if (c.eax != 0) goto loc_0005743D;  // 000573BE jnz 0x0005743D
    c.ebp = R32(c.esp + 0x128u);  // 000573C0 mov ebp, [esp+0x128]
loc_000573C7:
    Push(c, 0x0u);  // 000573C7 push 0x00
    Push(c, 0x0u);  // 000573C9 push 0x00
    Push(c, 0x0u);  // 000573CB push 0x00
    Push(c, 0x0u);  // 000573CD push 0x00
    Push(c, 0x100u);  // 000573CF push 0x100
    c.edx = c.esp + 0x2Cu;  // 000573D4 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 000573D8 push edx
    Push(c, 0x0u);  // 000573D9 push 0x00
    Push(c, 0x0u);  // 000573DB push 0x00
    c.eax = c.edi;  // 000573DD mov eax, edi
    CallAt(c, 0x00056E10, 0x000573E4);  // 000573DF call 0x00056E10
    c.esp = c.esp + 0x20u;  // 000573E4 add esp, 0x20
    if (c.ebp == 0) goto loc_00057421;  // 000573E9 jz 0x00057421
    if (c.ebp != 0x1u) goto loc_00057421;  // 000573EE jnz 0x00057421
    c.esi = c.ebx;  // 000573F0 mov esi, ebx
    c.eax = c.esp + 0x18u;  // 000573F2 lea eax, [esp+0x18]
loc_000573F6:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 000573F6 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 000573F8 mov cl, dl
    below = (c.edx & 0xFF) < uint32_t(R8(c.esi));
    if ((c.edx & 0xFF) != uint32_t(R8(c.esi))) goto loc_0005741A;  // 000573FC jnz 0x0005741A
    if ((c.ecx & 0xFF) != 0) {  // 00057400 jz 0x00057416
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 00057402 mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 00057405 mov cl, dl
        below = (c.edx & 0xFF) < uint32_t(R8(c.esi + 0x1u));
        if ((c.edx & 0xFF) != uint32_t(R8(c.esi + 0x1u))) goto loc_0005741A;  // 0005740A jnz 0x0005741A
        c.eax = c.eax + 0x2u;  // 0005740C add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0005740F add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_000573F6;  // 00057414 jnz 0x000573F6
    }
    c.eax = 0u;  // 00057416 xor eax, eax
    goto loc_0005742C;  // 00057418 jmp 0x0005742C
loc_0005741A:
    c.eax = below ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, -1
    goto loc_0005742C;  // 0005741F jmp 0x0005742C
loc_00057421:
    c.eax = c.ebx;  // 00057421 mov eax, ebx
    c.edx = c.esp + 0x18u;  // 00057423 lea edx, [esp+0x18]
    CallAt(c, 0x00056B80, 0x0005742C);  // 00057427 call 0x00056B80
loc_0005742C:
    if (c.eax == 0) goto loc_00057456;  // 0005742E jz 0x00057456
    Push(c, c.edi);  // 00057430 push edi
    CallAt(c, 0x00057260, 0x00057436);  // 00057431 call 0x00057260
    c.esp = c.esp + 0x4u;  // 00057436 add esp, 0x04
    if (c.eax == 0) goto loc_000573C7;  // 0005743B jz 0x000573C7
loc_0005743D:
    c.ecx = R32(c.esp + 0x14u);  // 0005743D mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00057441 mov edx, [esp+0x10]
    c.esi = Pop(c);  // 00057445 pop esi
    c.ebp = Pop(c);  // 00057446 pop ebp
    c.ebx = Pop(c);  // 00057447 pop ebx
    W32(c.edi + 0x10u, c.ecx);  // 00057448 mov [edi+0x10], ecx
    W32(c.edi + 0x14u, c.edx);  // 0005744B mov [edi+0x14], edx
    c.edi = Pop(c);  // 0005744E pop edi
    c.esp = c.esp + 0x10Cu;  // 0005744F add esp, 0x10C
    return Ret(c);  // 00057455 ret
loc_00057456:
    c.esi = Pop(c);  // 00057456 pop esi
    c.ebp = Pop(c);  // 00057457 pop ebp
    c.ebx = Pop(c);  // 00057458 pop ebx
    c.eax = 0u;  // 00057459 xor eax, eax
    c.edi = Pop(c);  // 0005745B pop edi
    c.esp = c.esp + 0x10Cu;  // 0005745C add esp, 0x10C
    return Ret(c);  // 00057462 ret
}

// Func_00057860 (00057860): not in the symbol list
void Func_00057860(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00057860 mov eax, [esp+0x04]
    if (c.eax == 0) {  // 00057866 jnz 0x0005786E
        c.eax = 0xFFFFFF9Au;  // 00057868 mov eax, 0xFFFFFF9A
        return Ret(c);  // 0005786D ret
    }
    Push(c, c.esi);  // 0005786E push esi
    c.esi = R32(c.eax + 0x7Cu);  // 0005786F mov esi, [eax+0x7C]
    if (c.esi == 0) {  // 00057874 jnz 0x0005787D
        c.eax = 0xFFFFFF9Au;  // 00057876 mov eax, 0xFFFFFF9A
        c.esi = Pop(c);  // 0005787B pop esi
        return Ret(c);  // 0005787C ret
    }
    c.eax = R32(c.esi + 0x4Cu);  // 0005787D mov eax, [esi+0x4C]
    Push(c, c.ebp);  // 00057880 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00057881 mov ebp, [esp+0x10]
    Push(c, c.edi);  // 00057885 push edi
    c.edi = R32(c.esi + 0x48u);  // 00057886 mov edi, [esi+0x48]
    c.edi = c.edi - c.eax;  // 00057889 sub edi, eax
    if (c.ebp == 0) {  // 0005788D jnz 0x00057895
        c.eax = c.edi;  // 0005788F mov eax, edi
        c.edi = Pop(c);  // 00057891 pop edi
        c.ebp = Pop(c);  // 00057892 pop ebp
        c.esi = Pop(c);  // 00057893 pop esi
        return Ret(c);  // 00057894 ret
    }
    c.ecx = R32(c.esp + 0x18u);  // 00057895 mov ecx, [esp+0x18]
    Push(c, c.ebx);  // 00057899 push ebx
    ua = c.ecx; ub = c.edi;
    c.ebx = c.edi;  // 0005789C mov ebx, edi
    if (ua <= ub) c.ebx = c.ecx;  // 0005789E cmovbe ebx, ecx
    if (c.ebx == 0) {  // 000578A3 jnz 0x000578AC
        c.ebx = Pop(c);  // 000578A5 pop ebx
        c.edi = Pop(c);  // 000578A6 pop edi
        c.ebp = Pop(c);  // 000578A7 pop ebp
        c.eax = 0u;  // 000578A8 xor eax, eax
        c.esi = Pop(c);  // 000578AA pop esi
        return Ret(c);  // 000578AB ret
    }
    c.ecx = R32(c.esi + 0x44u);  // 000578AC mov ecx, [esi+0x44]
    c.edx = R32(c.esi + 0x60u);  // 000578AF mov edx, [esi+0x60]
    Push(c, 0x0u);  // 000578B2 push 0x00
    c.ecx = c.ecx + c.eax;  // 000578B4 add ecx, eax
    Push(c, c.ecx);  // 000578B6 push ecx
    Push(c, c.edx);  // 000578B7 push edx
    CallAt(c, 0x001F06FB, 0x000578BD);  // 000578B8 call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 000578BD add esp, 0x0C
    if (c.eax == 0) goto loc_000578CC;  // 000578C2 jz 0x000578CC
loc_000578C4:
    c.ebx = Pop(c);  // 000578C4 pop ebx
    c.edi = Pop(c);  // 000578C5 pop edi
    c.ebp = Pop(c);  // 000578C6 pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 000578C7 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000578CA pop esi
    return Ret(c);  // 000578CB ret
loc_000578CC:
    c.eax = R32(c.esi + 0x60u);  // 000578CC mov eax, [esi+0x60]
    Push(c, c.eax);  // 000578CF push eax
    Push(c, 0x1u);  // 000578D0 push 0x01
    Push(c, c.edi);  // 000578D2 push edi
    Push(c, c.ebp);  // 000578D3 push ebp
    CallAt(c, 0x001F019A, 0x000578D9);  // 000578D4 call 0x001F019A
    c.esp = c.esp + 0x10u;  // 000578D9 add esp, 0x10
    if (c.eax != 0x1u) goto loc_000578C4;  // 000578DF jnz 0x000578C4
    c.eax = c.ebx;  // 000578E1 mov eax, ebx
    c.ebx = Pop(c);  // 000578E3 pop ebx
    c.edi = Pop(c);  // 000578E4 pop edi
    c.ebp = Pop(c);  // 000578E5 pop ebp
    c.esi = Pop(c);  // 000578E6 pop esi
    return Ret(c);  // 000578E7 ret
}

// Func_00057970 (00057970): not in the symbol list
void Func_00057970(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00057970 push esi
    c.esi = R32(c.esp + 0x8u);  // 00057971 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 00057977 jnz 0x00057980
        c.eax = 0xFFFFFF9Au;  // 00057979 mov eax, 0xFFFFFF9A
        c.esi = Pop(c);  // 0005797E pop esi
        return Ret(c);  // 0005797F ret
    }
    c.eax = R32(c.esi + 0x8u);  // 00057980 mov eax, [esi+0x08]
    c.ecx = R32(c.esi);  // 00057983 mov ecx, [esi]
    Push(c, c.ebx);  // 00057985 push ebx
    Push(c, c.ebp);  // 00057986 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00057987 mov ebp, [esp+0x18]
    ua = c.ebp; ub = c.eax;
    c.ebx = c.ebp;  // 0005798D mov ebx, ebp
    if (ua > ub) c.ebx = c.eax;  // 0005798F cmovnbe ebx, eax
    c.eax = R32(c.esi + 0x1Cu);  // 00057992 mov eax, [esi+0x1C]
    Push(c, 0x0u);  // 00057995 push 0x00
    c.eax = c.eax + 0x16u;  // 00057997 add eax, 0x16
    Push(c, c.eax);  // 0005799A push eax
    Push(c, c.ecx);  // 0005799B push ecx
    CallAt(c, 0x001F06FB, 0x000579A1);  // 0005799C call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 000579A1 add esp, 0x0C
    if (c.eax != 0) {  // 000579A6 jz 0x000579AF
        c.ebp = Pop(c);  // 000579A8 pop ebp
        c.ebx = Pop(c);  // 000579A9 pop ebx
        c.eax = c.eax | 0xFFFFFFFFu;  // 000579AA or eax, 0xFFFFFFFF
        c.esi = Pop(c);  // 000579AD pop esi
        return Ret(c);  // 000579AE ret
    }
    ua = c.ebx;
    Push(c, c.edi);  // 000579B1 push edi
    c.edi = R32(c.esp + 0x18u);  // 000579B2 mov edi, [esp+0x18]
    if (int32_t(ua) == 0) goto loc_000579D7;  // 000579B6 jbe 0x000579D7
    W8(c.edi, uint8_t(0x0u));  // 000579B8 mov byte ptr [edi], 0x00
    c.edx = R32(c.esi);  // 000579BB mov edx, [esi]
    Push(c, c.edx);  // 000579BD push edx
    Push(c, 0x1u);  // 000579BE push 0x01
    Push(c, c.ebx);  // 000579C0 push ebx
    Push(c, c.edi);  // 000579C1 push edi
    CallAt(c, 0x001F019A, 0x000579C7);  // 000579C2 call 0x001F019A
    c.esp = c.esp + 0x10u;  // 000579C7 add esp, 0x10
    if (c.eax == 0x1u) goto loc_000579D7;  // 000579CD jz 0x000579D7
    c.edi = Pop(c);  // 000579CF pop edi
    c.ebp = Pop(c);  // 000579D0 pop ebp
    c.ebx = Pop(c);  // 000579D1 pop ebx
    c.eax = c.eax | 0xFFFFFFFFu;  // 000579D2 or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000579D5 pop esi
    return Ret(c);  // 000579D6 ret
loc_000579D7:
    if (c.edi == 0) goto loc_000579E6;  // 000579D9 jz 0x000579E6
    c.esi = R32(c.esi + 0x8u);  // 000579DB mov esi, [esi+0x08]
    if (c.ebp <= c.esi) goto loc_000579E6;  // 000579E0 jbe 0x000579E6
    W8(c.esi + c.edi * 1, uint8_t(0x0u));  // 000579E2 mov byte ptr [esi+edi*1], 0x00
loc_000579E6:
    c.edi = Pop(c);  // 000579E6 pop edi
    c.ebp = Pop(c);  // 000579E7 pop ebp
    c.eax = c.ebx;  // 000579E8 mov eax, ebx
    c.ebx = Pop(c);  // 000579EA pop ebx
    c.esi = Pop(c);  // 000579EB pop esi
    return Ret(c);  // 000579EC ret
}

// Func_000579F0 (000579F0): not in the symbol list
void Func_000579F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x90u;  // 000579F0 sub esp, 0x90
    c.eax = R32(c.esp + 0x94u);  // 000579F6 mov eax, [esp+0x94]
    Push(c, c.esi);  // 000579FD push esi
    Push(c, 0x838080u);  // 000579FE push 0x838080
    Push(c, c.eax);  // 00057A03 push eax
    W32(c.esp + 0x14u, 0x0u);  // 00057A04 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x001EFFB3, 0x00057A11);  // 00057A0C call 0x001EFFB3
    c.esi = c.eax;  // 00057A11 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00057A13 add esp, 0x08
    if (c.esi == 0) {  // 00057A18 jnz 0x00057A22
        c.esi = Pop(c);  // 00057A1A pop esi
        c.esp = c.esp + 0x90u;  // 00057A1B add esp, 0x90
        return Ret(c);  // 00057A21 ret
    }
    Push(c, c.ebx);  // 00057A22 push ebx
    Push(c, c.edi);  // 00057A23 push edi
    Push(c, c.esi);  // 00057A24 push esi
    CallAt(c, 0x00056C20, 0x00057A2A);  // 00057A25 call 0x00056C20
    c.edi = c.eax;  // 00057A2A mov edi, eax
    c.esp = c.esp + 0x4u;  // 00057A2C add esp, 0x04
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00057A2F or ebx, 0xFFFFFFFF
    if (c.edi == 0) {  // 00057A34 jnz 0x00057A3A
        W32(c.esp + 0x14u, c.ebx);  // 00057A36 mov [esp+0x14], ebx
    }
    Push(c, 0x0u);  // 00057A3A push 0x00
    Push(c, c.edi);  // 00057A3C push edi
    Push(c, c.esi);  // 00057A3D push esi
    CallAt(c, 0x001F06FB, 0x00057A43);  // 00057A3E call 0x001F06FB
    c.esp = c.esp + 0xCu;  // 00057A43 add esp, 0x0C
    if (c.eax != 0) {  // 00057A48 jz 0x00057A4E
        W32(c.esp + 0x14u, c.ebx);  // 00057A4A mov [esp+0x14], ebx
    }
    Push(c, c.esi);  // 00057A4E push esi
    Push(c, 0x1u);  // 00057A4F push 0x01
    c.ecx = c.esp + 0x14u;  // 00057A51 lea ecx, [esp+0x14]
    Push(c, 0x4u);  // 00057A55 push 0x04
    Push(c, c.ecx);  // 00057A57 push ecx
    CallAt(c, 0x001F019A, 0x00057A5D);  // 00057A58 call 0x001F019A
    Push(c, c.esi);  // 00057A5D push esi
    Push(c, 0x1u);  // 00057A5E push 0x01
    c.edx = c.esp + 0x24u;  // 00057A60 lea edx, [esp+0x24]
    Push(c, 0x2u);  // 00057A64 push 0x02
    Push(c, c.edx);  // 00057A66 push edx
    CallAt(c, 0x001F019A, 0x00057A6C);  // 00057A67 call 0x001F019A
    Push(c, c.esi);  // 00057A6C push esi
    Push(c, 0x1u);  // 00057A6D push 0x01
    c.eax = c.esp + 0x40u;  // 00057A6F lea eax, [esp+0x40]
    Push(c, 0x2u);  // 00057A73 push 0x02
    Push(c, c.eax);  // 00057A75 push eax
    CallAt(c, 0x001F019A, 0x00057A7B);  // 00057A76 call 0x001F019A
    Push(c, c.esi);  // 00057A7B push esi
    Push(c, 0x1u);  // 00057A7C push 0x01
    c.ecx = c.esp + 0x48u;  // 00057A7E lea ecx, [esp+0x48]
    Push(c, 0x2u);  // 00057A82 push 0x02
    Push(c, c.ecx);  // 00057A84 push ecx
    CallAt(c, 0x001F019A, 0x00057A8A);  // 00057A85 call 0x001F019A
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x50u)))));  // 00057A8A movsx ebx, word ptr [esp+0x50]
    c.esp = c.esp + 0x40u;  // 00057A8F add esp, 0x40
    Push(c, c.esi);  // 00057A92 push esi
    Push(c, 0x1u);  // 00057A93 push 0x01
    c.edx = c.esp + 0x18u;  // 00057A95 lea edx, [esp+0x18]
    Push(c, 0x2u);  // 00057A99 push 0x02
    Push(c, c.edx);  // 00057A9B push edx
    W32(c.esp + 0x30u, c.ebx);  // 00057A9C mov [esp+0x30], ebx
    CallAt(c, 0x001F019A, 0x00057AA5);  // 00057AA0 call 0x001F019A
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x20u)))));  // 00057AA5 movsx eax, word ptr [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00057AAA add esp, 0x10
    if (c.eax != c.ebx) goto loc_00057AC1;  // 00057AAF jnz 0x00057AC1
    if (uint32_t(R16(c.esp + 0x18u)) != 0x0u) goto loc_00057AC1;  // 00057AB7 jnz 0x00057AC1
    if (uint32_t(R16(c.esp + 0xCu)) == 0x0u) goto loc_00057AC9;  // 00057ABF jz 0x00057AC9
loc_00057AC1:
    W32(c.esp + 0x14u, 0xFFFFFF99u);  // 00057AC1 mov dword ptr [esp+0x14], 0xFFFFFF99
loc_00057AC9:
    Push(c, c.ebp);  // 00057AC9 push ebp
    Push(c, c.esi);  // 00057ACA push esi
    Push(c, 0x1u);  // 00057ACB push 0x01
    c.ecx = c.esp + 0x18u;  // 00057ACD lea ecx, [esp+0x18]
    Push(c, 0x4u);  // 00057AD1 push 0x04
    Push(c, c.ecx);  // 00057AD3 push ecx
    CallAt(c, 0x001F019A, 0x00057AD9);  // 00057AD4 call 0x001F019A
    c.ebx = R32(c.esp + 0x20u);  // 00057AD9 mov ebx, [esp+0x20]
    Push(c, c.esi);  // 00057ADD push esi
    Push(c, 0x1u);  // 00057ADE push 0x01
    c.edx = c.esp + 0x28u;  // 00057AE0 lea edx, [esp+0x28]
    Push(c, 0x4u);  // 00057AE4 push 0x04
    Push(c, c.edx);  // 00057AE6 push edx
    W32(c.esp + 0x60u, c.ebx);  // 00057AE7 mov [esp+0x60], ebx
    CallAt(c, 0x001F019A, 0x00057AF0);  // 00057AEB call 0x001F019A
    c.ebp = R32(c.esp + 0x30u);  // 00057AF0 mov ebp, [esp+0x30]
    Push(c, c.esi);  // 00057AF4 push esi
    Push(c, 0x1u);  // 00057AF5 push 0x01
    c.eax = c.esp + 0x38u;  // 00057AF7 lea eax, [esp+0x38]
    Push(c, 0x2u);  // 00057AFB push 0x02
    Push(c, c.eax);  // 00057AFD push eax
    W32(c.esp + 0x74u, c.ebp);  // 00057AFE mov [esp+0x74], ebp
    CallAt(c, 0x001F019A, 0x00057B07);  // 00057B02 call 0x001F019A
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x40u)))));  // 00057B07 movsx ecx, word ptr [esp+0x40]
    c.edx = c.ebx + c.ebp * 1;  // 00057B0C lea edx, [ebx+ebp*1]
    c.esp = c.esp + 0x30u;  // 00057B0F add esp, 0x30
    ua = c.edi; ub = c.edx;
    W32(c.esp + 0x28u, c.ecx);  // 00057B14 mov [esp+0x28], ecx
    if (ua >= ub) {  // 00057B18 jb 0x00057B22
        c.eax = R32(c.esp + 0x18u);  // 00057B1A mov eax, [esp+0x18]
        if (c.eax == 0) goto loc_00057B38;  // 00057B20 jz 0x00057B38
    }
    Push(c, c.esi);  // 00057B22 push esi
    CallAt(c, 0x001F0790, 0x00057B28);  // 00057B23 call 0x001F0790
    c.esp = c.esp + 0x4u;  // 00057B28 add esp, 0x04
    c.ebp = Pop(c);  // 00057B2B pop ebp
    c.edi = Pop(c);  // 00057B2C pop edi
    c.ebx = Pop(c);  // 00057B2D pop ebx
    c.eax = 0u;  // 00057B2E xor eax, eax
    c.esi = Pop(c);  // 00057B30 pop esi
    c.esp = c.esp + 0x90u;  // 00057B31 add esp, 0x90
    return Ret(c);  // 00057B37 ret
loc_00057B38:
    c.eax = c.edi;  // 00057B38 mov eax, edi
    c.eax = c.eax - c.ebp;  // 00057B3A sub eax, ebp
    c.eax = c.eax - c.ebx;  // 00057B3C sub eax, ebx
    Push(c, 0x80u);  // 00057B3E push 0x80
    W32(c.esp + 0x24u, c.esi);  // 00057B43 mov [esp+0x24], esi
    W32(c.esp + 0x30u, c.eax);  // 00057B47 mov [esp+0x30], eax
    W32(c.esp + 0x40u, c.edi);  // 00057B4B mov [esp+0x40], edi
    W32(c.esp + 0xA0u, 0x0u);  // 00057B4F mov dword ptr [esp+0xA0], 0x00
    CallAt(c, 0x001F0D14, 0x00057B5F);  // 00057B5A call 0x001F0D14
    c.ebx = c.eax;  // 00057B5F mov ebx, eax
    c.ecx = 0x20u;  // 00057B61 mov ecx, 0x20
    c.esi = c.esp + 0x24u;  // 00057B66 lea esi, [esp+0x24]
    c.edi = c.ebx;  // 00057B6A mov edi, ebx
    Push(c, c.ebx);  // 00057B6C push ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 00057B6D rep movsd
    CallAt(c, 0x00057210, 0x00057B74);  // 00057B6F call 0x00057210
    c.esp = c.esp + 0x8u;  // 00057B74 add esp, 0x08
    c.ebp = Pop(c);  // 00057B77 pop ebp
    c.edi = Pop(c);  // 00057B78 pop edi
    c.eax = c.ebx;  // 00057B79 mov eax, ebx
    c.ebx = Pop(c);  // 00057B7B pop ebx
    c.esi = Pop(c);  // 00057B7C pop esi
    c.esp = c.esp + 0x90u;  // 00057B7D add esp, 0x90
    return Ret(c);  // 00057B83 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00056D50) { decomp::exact::Func_00056D50(ctx); }
DECOMP_FUNC(000571D0) { decomp::exact::Func_000571D0(ctx); }
DECOMP_FUNC(00057340) { decomp::exact::Func_00057340(ctx); }
DECOMP_FUNC(00057860) { decomp::exact::Func_00057860(ctx); }
DECOMP_FUNC(00057970) { decomp::exact::Func_00057970(ctx); }
DECOMP_FUNC(000579F0) { decomp::exact::Func_000579F0(ctx); }
