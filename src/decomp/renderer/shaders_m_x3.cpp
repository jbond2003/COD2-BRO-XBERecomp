// renderer/shaders: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00045590 (00045590): not in the symbol list
void Func_00045590(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00045593 push esi
    Push(c, c.edi);  // 00045594 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_000455BB;  // 00045595 jnl 0x000455BB
    c.esi = 0x1u;  // 00045597 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004559C shl esi, cl
loc_0004559E:
    c.edi = R32(0x3F8320u);  // 0004559E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 000455A4 or edi, esi
    c.ecx = c.ecx << 5u;  // 000455A6 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 000455A9 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 000455AF add ecx, eax
    c.edi = Pop(c);  // 000455B1 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 000455B2 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 000455B9 pop esi
    return Ret(c);  // 000455BA ret
loc_000455BB:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 000455BE jnl 0x000455C9
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 000455C0 mov esi, [eax*4+0x8314F8]
        goto loc_0004559E;  // 000455C7 jmp 0x0004559E
    }
    if (c.eax == 0x1Cu) {  // 000455CC jnz 0x000455D8
        Push(c, c.edx);  // 000455CE push edx
        Push(c, c.ecx);  // 000455CF push ecx
        CallAt(c, 0x003E8A20, 0x000455D5);  // 000455D0 call 0x003E8A20
        c.edi = Pop(c);  // 000455D5 pop edi
        c.esi = Pop(c);  // 000455D6 pop esi
        return Ret(c);  // 000455D7 ret
    }
    if (c.eax == 0x1Du) {  // 000455DB jnz 0x000455E7
        Push(c, c.edx);  // 000455DD push edx
        Push(c, c.ecx);  // 000455DE push ecx
        CallAt(c, 0x003E8BA0, 0x000455E4);  // 000455DF call 0x003E8BA0
        c.edi = Pop(c);  // 000455E4 pop edi
        c.esi = Pop(c);  // 000455E5 pop esi
        return Ret(c);  // 000455E6 ret
    }
    if (c.eax == 0x1Eu) {  // 000455EA jnz 0x000455F6
        Push(c, c.edx);  // 000455EC push edx
        Push(c, c.ecx);  // 000455ED push ecx
        CallAt(c, 0x003E8BF0, 0x000455F3);  // 000455EE call 0x003E8BF0
        c.edi = Pop(c);  // 000455F3 pop edi
        c.esi = Pop(c);  // 000455F4 pop esi
        return Ret(c);  // 000455F5 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 000455F9 jnle 0x00045603
        Push(c, c.edx);  // 000455FB push edx
        Push(c, c.eax);  // 000455FC push eax
        Push(c, c.ecx);  // 000455FD push ecx
        CallAt(c, 0x003E8B30, 0x00045603);  // 000455FE call 0x003E8B30
    }
    c.edi = Pop(c);  // 00045603 pop edi
    c.esi = Pop(c);  // 00045604 pop esi
    return Ret(c);  // 00045605 ret
}

// Func_00046850 (00046850): not in the symbol list
void Func_00046850(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00046850 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00046856 jnz 0x0004685D
        return Jump(c, 0x003E7440);  // 00046858 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004685D shl eax, 0x02
    Push(c, c.eax);  // 00046860 push eax
    CallAt(c, 0x003E7490, 0x00046866);  // 00046861 call 0x003E7490
    return Ret(c);  // 00046866 ret
}

// Func_000478F0 (000478F0): not in the symbol list
void Func_000478F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 000478F3 push esi
    Push(c, c.edi);  // 000478F4 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004791B;  // 000478F5 jnl 0x0004791B
    c.esi = 0x1u;  // 000478F7 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 000478FC shl esi, cl
loc_000478FE:
    c.edi = R32(0x3F8320u);  // 000478FE mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00047904 or edi, esi
    c.ecx = c.ecx << 5u;  // 00047906 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00047909 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004790F add ecx, eax
    c.edi = Pop(c);  // 00047911 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00047912 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00047919 pop esi
    return Ret(c);  // 0004791A ret
loc_0004791B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004791E jnl 0x00047929
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00047920 mov esi, [eax*4+0x8314F8]
        goto loc_000478FE;  // 00047927 jmp 0x000478FE
    }
    if (c.eax == 0x1Cu) {  // 0004792C jnz 0x00047938
        Push(c, c.edx);  // 0004792E push edx
        Push(c, c.ecx);  // 0004792F push ecx
        CallAt(c, 0x003E8A20, 0x00047935);  // 00047930 call 0x003E8A20
        c.edi = Pop(c);  // 00047935 pop edi
        c.esi = Pop(c);  // 00047936 pop esi
        return Ret(c);  // 00047937 ret
    }
    if (c.eax == 0x1Du) {  // 0004793B jnz 0x00047947
        Push(c, c.edx);  // 0004793D push edx
        Push(c, c.ecx);  // 0004793E push ecx
        CallAt(c, 0x003E8BA0, 0x00047944);  // 0004793F call 0x003E8BA0
        c.edi = Pop(c);  // 00047944 pop edi
        c.esi = Pop(c);  // 00047945 pop esi
        return Ret(c);  // 00047946 ret
    }
    if (c.eax == 0x1Eu) {  // 0004794A jnz 0x00047956
        Push(c, c.edx);  // 0004794C push edx
        Push(c, c.ecx);  // 0004794D push ecx
        CallAt(c, 0x003E8BF0, 0x00047953);  // 0004794E call 0x003E8BF0
        c.edi = Pop(c);  // 00047953 pop edi
        c.esi = Pop(c);  // 00047954 pop esi
        return Ret(c);  // 00047955 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00047959 jnle 0x00047963
        Push(c, c.edx);  // 0004795B push edx
        Push(c, c.eax);  // 0004795C push eax
        Push(c, c.ecx);  // 0004795D push ecx
        CallAt(c, 0x003E8B30, 0x00047963);  // 0004795E call 0x003E8B30
    }
    c.edi = Pop(c);  // 00047963 pop edi
    c.esi = Pop(c);  // 00047964 pop esi
    return Ret(c);  // 00047965 ret
}

// Func_00047970 (00047970): not in the symbol list
void Func_00047970(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00047970 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00047976 jnz 0x0004797D
        return Jump(c, 0x003E7440);  // 00047978 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004797D shl eax, 0x02
    Push(c, c.eax);  // 00047980 push eax
    CallAt(c, 0x003E7490, 0x00047986);  // 00047981 call 0x003E7490
    return Ret(c);  // 00047986 ret
}

// Func_00048860 (00048860): not in the symbol list
void Func_00048860(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00048863 push esi
    Push(c, c.edi);  // 00048864 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004888B;  // 00048865 jnl 0x0004888B
    c.esi = 0x1u;  // 00048867 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004886C shl esi, cl
loc_0004886E:
    c.edi = R32(0x3F8320u);  // 0004886E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00048874 or edi, esi
    c.ecx = c.ecx << 5u;  // 00048876 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00048879 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004887F add ecx, eax
    c.edi = Pop(c);  // 00048881 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00048882 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00048889 pop esi
    return Ret(c);  // 0004888A ret
loc_0004888B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004888E jnl 0x00048899
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00048890 mov esi, [eax*4+0x8314F8]
        goto loc_0004886E;  // 00048897 jmp 0x0004886E
    }
    if (c.eax == 0x1Cu) {  // 0004889C jnz 0x000488A8
        Push(c, c.edx);  // 0004889E push edx
        Push(c, c.ecx);  // 0004889F push ecx
        CallAt(c, 0x003E8A20, 0x000488A5);  // 000488A0 call 0x003E8A20
        c.edi = Pop(c);  // 000488A5 pop edi
        c.esi = Pop(c);  // 000488A6 pop esi
        return Ret(c);  // 000488A7 ret
    }
    if (c.eax == 0x1Du) {  // 000488AB jnz 0x000488B7
        Push(c, c.edx);  // 000488AD push edx
        Push(c, c.ecx);  // 000488AE push ecx
        CallAt(c, 0x003E8BA0, 0x000488B4);  // 000488AF call 0x003E8BA0
        c.edi = Pop(c);  // 000488B4 pop edi
        c.esi = Pop(c);  // 000488B5 pop esi
        return Ret(c);  // 000488B6 ret
    }
    if (c.eax == 0x1Eu) {  // 000488BA jnz 0x000488C6
        Push(c, c.edx);  // 000488BC push edx
        Push(c, c.ecx);  // 000488BD push ecx
        CallAt(c, 0x003E8BF0, 0x000488C3);  // 000488BE call 0x003E8BF0
        c.edi = Pop(c);  // 000488C3 pop edi
        c.esi = Pop(c);  // 000488C4 pop esi
        return Ret(c);  // 000488C5 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 000488C9 jnle 0x000488D3
        Push(c, c.edx);  // 000488CB push edx
        Push(c, c.eax);  // 000488CC push eax
        Push(c, c.ecx);  // 000488CD push ecx
        CallAt(c, 0x003E8B30, 0x000488D3);  // 000488CE call 0x003E8B30
    }
    c.edi = Pop(c);  // 000488D3 pop edi
    c.esi = Pop(c);  // 000488D4 pop esi
    return Ret(c);  // 000488D5 ret
}

// Func_000488E0 (000488E0): not in the symbol list
void Func_000488E0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000488E0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000488E6 jnz 0x000488ED
        return Jump(c, 0x003E7440);  // 000488E8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000488ED shl eax, 0x02
    Push(c, c.eax);  // 000488F0 push eax
    CallAt(c, 0x003E7490, 0x000488F6);  // 000488F1 call 0x003E7490
    return Ret(c);  // 000488F6 ret
}

// Func_0004ABC0 (0004ABC0): not in the symbol list
void Func_0004ABC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0004ABC3 push esi
    Push(c, c.edi);  // 0004ABC4 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004ABEB;  // 0004ABC5 jnl 0x0004ABEB
    c.esi = 0x1u;  // 0004ABC7 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004ABCC shl esi, cl
loc_0004ABCE:
    c.edi = R32(0x3F8320u);  // 0004ABCE mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0004ABD4 or edi, esi
    c.ecx = c.ecx << 5u;  // 0004ABD6 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0004ABD9 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004ABDF add ecx, eax
    c.edi = Pop(c);  // 0004ABE1 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0004ABE2 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0004ABE9 pop esi
    return Ret(c);  // 0004ABEA ret
loc_0004ABEB:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004ABEE jnl 0x0004ABF9
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0004ABF0 mov esi, [eax*4+0x8314F8]
        goto loc_0004ABCE;  // 0004ABF7 jmp 0x0004ABCE
    }
    if (c.eax == 0x1Cu) {  // 0004ABFC jnz 0x0004AC08
        Push(c, c.edx);  // 0004ABFE push edx
        Push(c, c.ecx);  // 0004ABFF push ecx
        CallAt(c, 0x003E8A20, 0x0004AC05);  // 0004AC00 call 0x003E8A20
        c.edi = Pop(c);  // 0004AC05 pop edi
        c.esi = Pop(c);  // 0004AC06 pop esi
        return Ret(c);  // 0004AC07 ret
    }
    if (c.eax == 0x1Du) {  // 0004AC0B jnz 0x0004AC17
        Push(c, c.edx);  // 0004AC0D push edx
        Push(c, c.ecx);  // 0004AC0E push ecx
        CallAt(c, 0x003E8BA0, 0x0004AC14);  // 0004AC0F call 0x003E8BA0
        c.edi = Pop(c);  // 0004AC14 pop edi
        c.esi = Pop(c);  // 0004AC15 pop esi
        return Ret(c);  // 0004AC16 ret
    }
    if (c.eax == 0x1Eu) {  // 0004AC1A jnz 0x0004AC26
        Push(c, c.edx);  // 0004AC1C push edx
        Push(c, c.ecx);  // 0004AC1D push ecx
        CallAt(c, 0x003E8BF0, 0x0004AC23);  // 0004AC1E call 0x003E8BF0
        c.edi = Pop(c);  // 0004AC23 pop edi
        c.esi = Pop(c);  // 0004AC24 pop esi
        return Ret(c);  // 0004AC25 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0004AC29 jnle 0x0004AC33
        Push(c, c.edx);  // 0004AC2B push edx
        Push(c, c.eax);  // 0004AC2C push eax
        Push(c, c.ecx);  // 0004AC2D push ecx
        CallAt(c, 0x003E8B30, 0x0004AC33);  // 0004AC2E call 0x003E8B30
    }
    c.edi = Pop(c);  // 0004AC33 pop edi
    c.esi = Pop(c);  // 0004AC34 pop esi
    return Ret(c);  // 0004AC35 ret
}

// Func_0004AC40 (0004AC40): not in the symbol list
void Func_0004AC40(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0004AC40 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0004AC46 jnz 0x0004AC4D
        return Jump(c, 0x003E7440);  // 0004AC48 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004AC4D shl eax, 0x02
    Push(c, c.eax);  // 0004AC50 push eax
    CallAt(c, 0x003E7490, 0x0004AC56);  // 0004AC51 call 0x003E7490
    return Ret(c);  // 0004AC56 ret
}

// Func_0004B340 (0004B340): not in the symbol list
void Func_0004B340(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0004B343 push esi
    Push(c, c.edi);  // 0004B344 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004B36B;  // 0004B345 jnl 0x0004B36B
    c.esi = 0x1u;  // 0004B347 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004B34C shl esi, cl
loc_0004B34E:
    c.edi = R32(0x3F8320u);  // 0004B34E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0004B354 or edi, esi
    c.ecx = c.ecx << 5u;  // 0004B356 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0004B359 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004B35F add ecx, eax
    c.edi = Pop(c);  // 0004B361 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0004B362 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0004B369 pop esi
    return Ret(c);  // 0004B36A ret
loc_0004B36B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004B36E jnl 0x0004B379
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0004B370 mov esi, [eax*4+0x8314F8]
        goto loc_0004B34E;  // 0004B377 jmp 0x0004B34E
    }
    if (c.eax == 0x1Cu) {  // 0004B37C jnz 0x0004B388
        Push(c, c.edx);  // 0004B37E push edx
        Push(c, c.ecx);  // 0004B37F push ecx
        CallAt(c, 0x003E8A20, 0x0004B385);  // 0004B380 call 0x003E8A20
        c.edi = Pop(c);  // 0004B385 pop edi
        c.esi = Pop(c);  // 0004B386 pop esi
        return Ret(c);  // 0004B387 ret
    }
    if (c.eax == 0x1Du) {  // 0004B38B jnz 0x0004B397
        Push(c, c.edx);  // 0004B38D push edx
        Push(c, c.ecx);  // 0004B38E push ecx
        CallAt(c, 0x003E8BA0, 0x0004B394);  // 0004B38F call 0x003E8BA0
        c.edi = Pop(c);  // 0004B394 pop edi
        c.esi = Pop(c);  // 0004B395 pop esi
        return Ret(c);  // 0004B396 ret
    }
    if (c.eax == 0x1Eu) {  // 0004B39A jnz 0x0004B3A6
        Push(c, c.edx);  // 0004B39C push edx
        Push(c, c.ecx);  // 0004B39D push ecx
        CallAt(c, 0x003E8BF0, 0x0004B3A3);  // 0004B39E call 0x003E8BF0
        c.edi = Pop(c);  // 0004B3A3 pop edi
        c.esi = Pop(c);  // 0004B3A4 pop esi
        return Ret(c);  // 0004B3A5 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0004B3A9 jnle 0x0004B3B3
        Push(c, c.edx);  // 0004B3AB push edx
        Push(c, c.eax);  // 0004B3AC push eax
        Push(c, c.ecx);  // 0004B3AD push ecx
        CallAt(c, 0x003E8B30, 0x0004B3B3);  // 0004B3AE call 0x003E8B30
    }
    c.edi = Pop(c);  // 0004B3B3 pop edi
    c.esi = Pop(c);  // 0004B3B4 pop esi
    return Ret(c);  // 0004B3B5 ret
}

// Func_0004B3C0 (0004B3C0): not in the symbol list
void Func_0004B3C0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0004B3C0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0004B3C6 jnz 0x0004B3CD
        return Jump(c, 0x003E7440);  // 0004B3C8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004B3CD shl eax, 0x02
    Push(c, c.eax);  // 0004B3D0 push eax
    CallAt(c, 0x003E7490, 0x0004B3D6);  // 0004B3D1 call 0x003E7490
    return Ret(c);  // 0004B3D6 ret
}

// Func_0004BB00 (0004BB00): not in the symbol list
void Func_0004BB00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0004BB03 push esi
    Push(c, c.edi);  // 0004BB04 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004BB2B;  // 0004BB05 jnl 0x0004BB2B
    c.esi = 0x1u;  // 0004BB07 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004BB0C shl esi, cl
loc_0004BB0E:
    c.edi = R32(0x3F8320u);  // 0004BB0E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0004BB14 or edi, esi
    c.ecx = c.ecx << 5u;  // 0004BB16 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0004BB19 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004BB1F add ecx, eax
    c.edi = Pop(c);  // 0004BB21 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0004BB22 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0004BB29 pop esi
    return Ret(c);  // 0004BB2A ret
loc_0004BB2B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004BB2E jnl 0x0004BB39
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0004BB30 mov esi, [eax*4+0x8314F8]
        goto loc_0004BB0E;  // 0004BB37 jmp 0x0004BB0E
    }
    if (c.eax == 0x1Cu) {  // 0004BB3C jnz 0x0004BB48
        Push(c, c.edx);  // 0004BB3E push edx
        Push(c, c.ecx);  // 0004BB3F push ecx
        CallAt(c, 0x003E8A20, 0x0004BB45);  // 0004BB40 call 0x003E8A20
        c.edi = Pop(c);  // 0004BB45 pop edi
        c.esi = Pop(c);  // 0004BB46 pop esi
        return Ret(c);  // 0004BB47 ret
    }
    if (c.eax == 0x1Du) {  // 0004BB4B jnz 0x0004BB57
        Push(c, c.edx);  // 0004BB4D push edx
        Push(c, c.ecx);  // 0004BB4E push ecx
        CallAt(c, 0x003E8BA0, 0x0004BB54);  // 0004BB4F call 0x003E8BA0
        c.edi = Pop(c);  // 0004BB54 pop edi
        c.esi = Pop(c);  // 0004BB55 pop esi
        return Ret(c);  // 0004BB56 ret
    }
    if (c.eax == 0x1Eu) {  // 0004BB5A jnz 0x0004BB66
        Push(c, c.edx);  // 0004BB5C push edx
        Push(c, c.ecx);  // 0004BB5D push ecx
        CallAt(c, 0x003E8BF0, 0x0004BB63);  // 0004BB5E call 0x003E8BF0
        c.edi = Pop(c);  // 0004BB63 pop edi
        c.esi = Pop(c);  // 0004BB64 pop esi
        return Ret(c);  // 0004BB65 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0004BB69 jnle 0x0004BB73
        Push(c, c.edx);  // 0004BB6B push edx
        Push(c, c.eax);  // 0004BB6C push eax
        Push(c, c.ecx);  // 0004BB6D push ecx
        CallAt(c, 0x003E8B30, 0x0004BB73);  // 0004BB6E call 0x003E8B30
    }
    c.edi = Pop(c);  // 0004BB73 pop edi
    c.esi = Pop(c);  // 0004BB74 pop esi
    return Ret(c);  // 0004BB75 ret
}

// Func_0004BB80 (0004BB80): not in the symbol list
void Func_0004BB80(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0004BB80 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0004BB86 jnz 0x0004BB8D
        return Jump(c, 0x003E7440);  // 0004BB88 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004BB8D shl eax, 0x02
    Push(c, c.eax);  // 0004BB90 push eax
    CallAt(c, 0x003E7490, 0x0004BB96);  // 0004BB91 call 0x003E7490
    return Ret(c);  // 0004BB96 ret
}

// Func_0004C240 (0004C240): not in the symbol list
void Func_0004C240(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0004C243 push esi
    Push(c, c.edi);  // 0004C244 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004C26B;  // 0004C245 jnl 0x0004C26B
    c.esi = 0x1u;  // 0004C247 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004C24C shl esi, cl
loc_0004C24E:
    c.edi = R32(0x3F8320u);  // 0004C24E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0004C254 or edi, esi
    c.ecx = c.ecx << 5u;  // 0004C256 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0004C259 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004C25F add ecx, eax
    c.edi = Pop(c);  // 0004C261 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0004C262 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0004C269 pop esi
    return Ret(c);  // 0004C26A ret
loc_0004C26B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004C26E jnl 0x0004C279
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0004C270 mov esi, [eax*4+0x8314F8]
        goto loc_0004C24E;  // 0004C277 jmp 0x0004C24E
    }
    if (c.eax == 0x1Cu) {  // 0004C27C jnz 0x0004C288
        Push(c, c.edx);  // 0004C27E push edx
        Push(c, c.ecx);  // 0004C27F push ecx
        CallAt(c, 0x003E8A20, 0x0004C285);  // 0004C280 call 0x003E8A20
        c.edi = Pop(c);  // 0004C285 pop edi
        c.esi = Pop(c);  // 0004C286 pop esi
        return Ret(c);  // 0004C287 ret
    }
    if (c.eax == 0x1Du) {  // 0004C28B jnz 0x0004C297
        Push(c, c.edx);  // 0004C28D push edx
        Push(c, c.ecx);  // 0004C28E push ecx
        CallAt(c, 0x003E8BA0, 0x0004C294);  // 0004C28F call 0x003E8BA0
        c.edi = Pop(c);  // 0004C294 pop edi
        c.esi = Pop(c);  // 0004C295 pop esi
        return Ret(c);  // 0004C296 ret
    }
    if (c.eax == 0x1Eu) {  // 0004C29A jnz 0x0004C2A6
        Push(c, c.edx);  // 0004C29C push edx
        Push(c, c.ecx);  // 0004C29D push ecx
        CallAt(c, 0x003E8BF0, 0x0004C2A3);  // 0004C29E call 0x003E8BF0
        c.edi = Pop(c);  // 0004C2A3 pop edi
        c.esi = Pop(c);  // 0004C2A4 pop esi
        return Ret(c);  // 0004C2A5 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0004C2A9 jnle 0x0004C2B3
        Push(c, c.edx);  // 0004C2AB push edx
        Push(c, c.eax);  // 0004C2AC push eax
        Push(c, c.ecx);  // 0004C2AD push ecx
        CallAt(c, 0x003E8B30, 0x0004C2B3);  // 0004C2AE call 0x003E8B30
    }
    c.edi = Pop(c);  // 0004C2B3 pop edi
    c.esi = Pop(c);  // 0004C2B4 pop esi
    return Ret(c);  // 0004C2B5 ret
}

// Func_0004C2C0 (0004C2C0): not in the symbol list
void Func_0004C2C0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0004C2C0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0004C2C6 jnz 0x0004C2CD
        return Jump(c, 0x003E7440);  // 0004C2C8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004C2CD shl eax, 0x02
    Push(c, c.eax);  // 0004C2D0 push eax
    CallAt(c, 0x003E7490, 0x0004C2D6);  // 0004C2D1 call 0x003E7490
    return Ret(c);  // 0004C2D6 ret
}

// Func_0004C9B0 (0004C9B0): not in the symbol list
void Func_0004C9B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0004C9B3 push esi
    Push(c, c.edi);  // 0004C9B4 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004C9DB;  // 0004C9B5 jnl 0x0004C9DB
    c.esi = 0x1u;  // 0004C9B7 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004C9BC shl esi, cl
loc_0004C9BE:
    c.edi = R32(0x3F8320u);  // 0004C9BE mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0004C9C4 or edi, esi
    c.ecx = c.ecx << 5u;  // 0004C9C6 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0004C9C9 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004C9CF add ecx, eax
    c.edi = Pop(c);  // 0004C9D1 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0004C9D2 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0004C9D9 pop esi
    return Ret(c);  // 0004C9DA ret
loc_0004C9DB:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004C9DE jnl 0x0004C9E9
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0004C9E0 mov esi, [eax*4+0x8314F8]
        goto loc_0004C9BE;  // 0004C9E7 jmp 0x0004C9BE
    }
    if (c.eax == 0x1Cu) {  // 0004C9EC jnz 0x0004C9F8
        Push(c, c.edx);  // 0004C9EE push edx
        Push(c, c.ecx);  // 0004C9EF push ecx
        CallAt(c, 0x003E8A20, 0x0004C9F5);  // 0004C9F0 call 0x003E8A20
        c.edi = Pop(c);  // 0004C9F5 pop edi
        c.esi = Pop(c);  // 0004C9F6 pop esi
        return Ret(c);  // 0004C9F7 ret
    }
    if (c.eax == 0x1Du) {  // 0004C9FB jnz 0x0004CA07
        Push(c, c.edx);  // 0004C9FD push edx
        Push(c, c.ecx);  // 0004C9FE push ecx
        CallAt(c, 0x003E8BA0, 0x0004CA04);  // 0004C9FF call 0x003E8BA0
        c.edi = Pop(c);  // 0004CA04 pop edi
        c.esi = Pop(c);  // 0004CA05 pop esi
        return Ret(c);  // 0004CA06 ret
    }
    if (c.eax == 0x1Eu) {  // 0004CA0A jnz 0x0004CA16
        Push(c, c.edx);  // 0004CA0C push edx
        Push(c, c.ecx);  // 0004CA0D push ecx
        CallAt(c, 0x003E8BF0, 0x0004CA13);  // 0004CA0E call 0x003E8BF0
        c.edi = Pop(c);  // 0004CA13 pop edi
        c.esi = Pop(c);  // 0004CA14 pop esi
        return Ret(c);  // 0004CA15 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0004CA19 jnle 0x0004CA23
        Push(c, c.edx);  // 0004CA1B push edx
        Push(c, c.eax);  // 0004CA1C push eax
        Push(c, c.ecx);  // 0004CA1D push ecx
        CallAt(c, 0x003E8B30, 0x0004CA23);  // 0004CA1E call 0x003E8B30
    }
    c.edi = Pop(c);  // 0004CA23 pop edi
    c.esi = Pop(c);  // 0004CA24 pop esi
    return Ret(c);  // 0004CA25 ret
}

// Func_0004CA30 (0004CA30): not in the symbol list
void Func_0004CA30(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0004CA30 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0004CA36 jnz 0x0004CA3D
        return Jump(c, 0x003E7440);  // 0004CA38 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004CA3D shl eax, 0x02
    Push(c, c.eax);  // 0004CA40 push eax
    CallAt(c, 0x003E7490, 0x0004CA46);  // 0004CA41 call 0x003E7490
    return Ret(c);  // 0004CA46 ret
}

// Func_0004D340 (0004D340): not in the symbol list
void Func_0004D340(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0004D343 push esi
    Push(c, c.edi);  // 0004D344 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004D36B;  // 0004D345 jnl 0x0004D36B
    c.esi = 0x1u;  // 0004D347 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004D34C shl esi, cl
loc_0004D34E:
    c.edi = R32(0x3F8320u);  // 0004D34E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0004D354 or edi, esi
    c.ecx = c.ecx << 5u;  // 0004D356 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0004D359 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004D35F add ecx, eax
    c.edi = Pop(c);  // 0004D361 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0004D362 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0004D369 pop esi
    return Ret(c);  // 0004D36A ret
loc_0004D36B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004D36E jnl 0x0004D379
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0004D370 mov esi, [eax*4+0x8314F8]
        goto loc_0004D34E;  // 0004D377 jmp 0x0004D34E
    }
    if (c.eax == 0x1Cu) {  // 0004D37C jnz 0x0004D388
        Push(c, c.edx);  // 0004D37E push edx
        Push(c, c.ecx);  // 0004D37F push ecx
        CallAt(c, 0x003E8A20, 0x0004D385);  // 0004D380 call 0x003E8A20
        c.edi = Pop(c);  // 0004D385 pop edi
        c.esi = Pop(c);  // 0004D386 pop esi
        return Ret(c);  // 0004D387 ret
    }
    if (c.eax == 0x1Du) {  // 0004D38B jnz 0x0004D397
        Push(c, c.edx);  // 0004D38D push edx
        Push(c, c.ecx);  // 0004D38E push ecx
        CallAt(c, 0x003E8BA0, 0x0004D394);  // 0004D38F call 0x003E8BA0
        c.edi = Pop(c);  // 0004D394 pop edi
        c.esi = Pop(c);  // 0004D395 pop esi
        return Ret(c);  // 0004D396 ret
    }
    if (c.eax == 0x1Eu) {  // 0004D39A jnz 0x0004D3A6
        Push(c, c.edx);  // 0004D39C push edx
        Push(c, c.ecx);  // 0004D39D push ecx
        CallAt(c, 0x003E8BF0, 0x0004D3A3);  // 0004D39E call 0x003E8BF0
        c.edi = Pop(c);  // 0004D3A3 pop edi
        c.esi = Pop(c);  // 0004D3A4 pop esi
        return Ret(c);  // 0004D3A5 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0004D3A9 jnle 0x0004D3B3
        Push(c, c.edx);  // 0004D3AB push edx
        Push(c, c.eax);  // 0004D3AC push eax
        Push(c, c.ecx);  // 0004D3AD push ecx
        CallAt(c, 0x003E8B30, 0x0004D3B3);  // 0004D3AE call 0x003E8B30
    }
    c.edi = Pop(c);  // 0004D3B3 pop edi
    c.esi = Pop(c);  // 0004D3B4 pop esi
    return Ret(c);  // 0004D3B5 ret
}

// Func_0004D3C0 (0004D3C0): not in the symbol list
void Func_0004D3C0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0004D3C0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0004D3C6 jnz 0x0004D3CD
        return Jump(c, 0x003E7440);  // 0004D3C8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004D3CD shl eax, 0x02
    Push(c, c.eax);  // 0004D3D0 push eax
    CallAt(c, 0x003E7490, 0x0004D3D6);  // 0004D3D1 call 0x003E7490
    return Ret(c);  // 0004D3D6 ret
}

// Func_0004DB40 (0004DB40): not in the symbol list
void Func_0004DB40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0004DB43 push esi
    Push(c, c.edi);  // 0004DB44 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004DB6B;  // 0004DB45 jnl 0x0004DB6B
    c.esi = 0x1u;  // 0004DB47 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004DB4C shl esi, cl
loc_0004DB4E:
    c.edi = R32(0x3F8320u);  // 0004DB4E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0004DB54 or edi, esi
    c.ecx = c.ecx << 5u;  // 0004DB56 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0004DB59 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004DB5F add ecx, eax
    c.edi = Pop(c);  // 0004DB61 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0004DB62 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0004DB69 pop esi
    return Ret(c);  // 0004DB6A ret
loc_0004DB6B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004DB6E jnl 0x0004DB79
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0004DB70 mov esi, [eax*4+0x8314F8]
        goto loc_0004DB4E;  // 0004DB77 jmp 0x0004DB4E
    }
    if (c.eax == 0x1Cu) {  // 0004DB7C jnz 0x0004DB88
        Push(c, c.edx);  // 0004DB7E push edx
        Push(c, c.ecx);  // 0004DB7F push ecx
        CallAt(c, 0x003E8A20, 0x0004DB85);  // 0004DB80 call 0x003E8A20
        c.edi = Pop(c);  // 0004DB85 pop edi
        c.esi = Pop(c);  // 0004DB86 pop esi
        return Ret(c);  // 0004DB87 ret
    }
    if (c.eax == 0x1Du) {  // 0004DB8B jnz 0x0004DB97
        Push(c, c.edx);  // 0004DB8D push edx
        Push(c, c.ecx);  // 0004DB8E push ecx
        CallAt(c, 0x003E8BA0, 0x0004DB94);  // 0004DB8F call 0x003E8BA0
        c.edi = Pop(c);  // 0004DB94 pop edi
        c.esi = Pop(c);  // 0004DB95 pop esi
        return Ret(c);  // 0004DB96 ret
    }
    if (c.eax == 0x1Eu) {  // 0004DB9A jnz 0x0004DBA6
        Push(c, c.edx);  // 0004DB9C push edx
        Push(c, c.ecx);  // 0004DB9D push ecx
        CallAt(c, 0x003E8BF0, 0x0004DBA3);  // 0004DB9E call 0x003E8BF0
        c.edi = Pop(c);  // 0004DBA3 pop edi
        c.esi = Pop(c);  // 0004DBA4 pop esi
        return Ret(c);  // 0004DBA5 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0004DBA9 jnle 0x0004DBB3
        Push(c, c.edx);  // 0004DBAB push edx
        Push(c, c.eax);  // 0004DBAC push eax
        Push(c, c.ecx);  // 0004DBAD push ecx
        CallAt(c, 0x003E8B30, 0x0004DBB3);  // 0004DBAE call 0x003E8B30
    }
    c.edi = Pop(c);  // 0004DBB3 pop edi
    c.esi = Pop(c);  // 0004DBB4 pop esi
    return Ret(c);  // 0004DBB5 ret
}

// Func_0004DBC0 (0004DBC0): not in the symbol list
void Func_0004DBC0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0004DBC0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0004DBC6 jnz 0x0004DBCD
        return Jump(c, 0x003E7440);  // 0004DBC8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004DBCD shl eax, 0x02
    Push(c, c.eax);  // 0004DBD0 push eax
    CallAt(c, 0x003E7490, 0x0004DBD6);  // 0004DBD1 call 0x003E7490
    return Ret(c);  // 0004DBD6 ret
}

// Func_0004E230 (0004E230): not in the symbol list
void Func_0004E230(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0004E233 push esi
    Push(c, c.edi);  // 0004E234 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004E25B;  // 0004E235 jnl 0x0004E25B
    c.esi = 0x1u;  // 0004E237 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004E23C shl esi, cl
loc_0004E23E:
    c.edi = R32(0x3F8320u);  // 0004E23E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0004E244 or edi, esi
    c.ecx = c.ecx << 5u;  // 0004E246 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0004E249 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004E24F add ecx, eax
    c.edi = Pop(c);  // 0004E251 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0004E252 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0004E259 pop esi
    return Ret(c);  // 0004E25A ret
loc_0004E25B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004E25E jnl 0x0004E269
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0004E260 mov esi, [eax*4+0x8314F8]
        goto loc_0004E23E;  // 0004E267 jmp 0x0004E23E
    }
    if (c.eax == 0x1Cu) {  // 0004E26C jnz 0x0004E278
        Push(c, c.edx);  // 0004E26E push edx
        Push(c, c.ecx);  // 0004E26F push ecx
        CallAt(c, 0x003E8A20, 0x0004E275);  // 0004E270 call 0x003E8A20
        c.edi = Pop(c);  // 0004E275 pop edi
        c.esi = Pop(c);  // 0004E276 pop esi
        return Ret(c);  // 0004E277 ret
    }
    if (c.eax == 0x1Du) {  // 0004E27B jnz 0x0004E287
        Push(c, c.edx);  // 0004E27D push edx
        Push(c, c.ecx);  // 0004E27E push ecx
        CallAt(c, 0x003E8BA0, 0x0004E284);  // 0004E27F call 0x003E8BA0
        c.edi = Pop(c);  // 0004E284 pop edi
        c.esi = Pop(c);  // 0004E285 pop esi
        return Ret(c);  // 0004E286 ret
    }
    if (c.eax == 0x1Eu) {  // 0004E28A jnz 0x0004E296
        Push(c, c.edx);  // 0004E28C push edx
        Push(c, c.ecx);  // 0004E28D push ecx
        CallAt(c, 0x003E8BF0, 0x0004E293);  // 0004E28E call 0x003E8BF0
        c.edi = Pop(c);  // 0004E293 pop edi
        c.esi = Pop(c);  // 0004E294 pop esi
        return Ret(c);  // 0004E295 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0004E299 jnle 0x0004E2A3
        Push(c, c.edx);  // 0004E29B push edx
        Push(c, c.eax);  // 0004E29C push eax
        Push(c, c.ecx);  // 0004E29D push ecx
        CallAt(c, 0x003E8B30, 0x0004E2A3);  // 0004E29E call 0x003E8B30
    }
    c.edi = Pop(c);  // 0004E2A3 pop edi
    c.esi = Pop(c);  // 0004E2A4 pop esi
    return Ret(c);  // 0004E2A5 ret
}

// Func_0004E2B0 (0004E2B0): not in the symbol list
void Func_0004E2B0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0004E2B0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0004E2B6 jnz 0x0004E2BD
        return Jump(c, 0x003E7440);  // 0004E2B8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004E2BD shl eax, 0x02
    Push(c, c.eax);  // 0004E2C0 push eax
    CallAt(c, 0x003E7490, 0x0004E2C6);  // 0004E2C1 call 0x003E7490
    return Ret(c);  // 0004E2C6 ret
}

// Func_0004EE10 (0004EE10): not in the symbol list
void Func_0004EE10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 0004EE13 push esi
    Push(c, c.edi);  // 0004EE14 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004EE3B;  // 0004EE15 jnl 0x0004EE3B
    c.esi = 0x1u;  // 0004EE17 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004EE1C shl esi, cl
loc_0004EE1E:
    c.edi = R32(0x3F8320u);  // 0004EE1E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 0004EE24 or edi, esi
    c.ecx = c.ecx << 5u;  // 0004EE26 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 0004EE29 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004EE2F add ecx, eax
    c.edi = Pop(c);  // 0004EE31 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 0004EE32 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 0004EE39 pop esi
    return Ret(c);  // 0004EE3A ret
loc_0004EE3B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004EE3E jnl 0x0004EE49
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 0004EE40 mov esi, [eax*4+0x8314F8]
        goto loc_0004EE1E;  // 0004EE47 jmp 0x0004EE1E
    }
    if (c.eax == 0x1Cu) {  // 0004EE4C jnz 0x0004EE58
        Push(c, c.edx);  // 0004EE4E push edx
        Push(c, c.ecx);  // 0004EE4F push ecx
        CallAt(c, 0x003E8A20, 0x0004EE55);  // 0004EE50 call 0x003E8A20
        c.edi = Pop(c);  // 0004EE55 pop edi
        c.esi = Pop(c);  // 0004EE56 pop esi
        return Ret(c);  // 0004EE57 ret
    }
    if (c.eax == 0x1Du) {  // 0004EE5B jnz 0x0004EE67
        Push(c, c.edx);  // 0004EE5D push edx
        Push(c, c.ecx);  // 0004EE5E push ecx
        CallAt(c, 0x003E8BA0, 0x0004EE64);  // 0004EE5F call 0x003E8BA0
        c.edi = Pop(c);  // 0004EE64 pop edi
        c.esi = Pop(c);  // 0004EE65 pop esi
        return Ret(c);  // 0004EE66 ret
    }
    if (c.eax == 0x1Eu) {  // 0004EE6A jnz 0x0004EE76
        Push(c, c.edx);  // 0004EE6C push edx
        Push(c, c.ecx);  // 0004EE6D push ecx
        CallAt(c, 0x003E8BF0, 0x0004EE73);  // 0004EE6E call 0x003E8BF0
        c.edi = Pop(c);  // 0004EE73 pop edi
        c.esi = Pop(c);  // 0004EE74 pop esi
        return Ret(c);  // 0004EE75 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 0004EE79 jnle 0x0004EE83
        Push(c, c.edx);  // 0004EE7B push edx
        Push(c, c.eax);  // 0004EE7C push eax
        Push(c, c.ecx);  // 0004EE7D push ecx
        CallAt(c, 0x003E8B30, 0x0004EE83);  // 0004EE7E call 0x003E8B30
    }
    c.edi = Pop(c);  // 0004EE83 pop edi
    c.esi = Pop(c);  // 0004EE84 pop esi
    return Ret(c);  // 0004EE85 ret
}

// Func_0004EE90 (0004EE90): not in the symbol list
void Func_0004EE90(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0004EE90 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0004EE96 jnz 0x0004EE9D
        return Jump(c, 0x003E7440);  // 0004EE98 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004EE9D shl eax, 0x02
    Push(c, c.eax);  // 0004EEA0 push eax
    CallAt(c, 0x003E7490, 0x0004EEA6);  // 0004EEA1 call 0x003E7490
    return Ret(c);  // 0004EEA6 ret
}

// Func_000508B0 (000508B0): not in the symbol list
void Func_000508B0(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 000508B0 sub esp, 0x20
    Push(c, 0x7B665Cu);  // 000508B3 push 0x7B665C
    c.ecx = c.esp + 0x4u;  // 000508B8 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x000508C1);  // 000508BC call 0x00011060
    Push(c, 0x508A0u);  // 000508C1 push 0x508A0
    return Jump(c, 0x000508C6);  // 000508C1 runs on into 000508C6
}

// Func_00050FB0 (00050FB0): not in the symbol list
void Func_00050FB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00050FB3 push esi
    Push(c, c.edi);  // 00050FB4 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00050FDB;  // 00050FB5 jnl 0x00050FDB
    c.esi = 0x1u;  // 00050FB7 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 00050FBC shl esi, cl
loc_00050FBE:
    c.edi = R32(0x3F8320u);  // 00050FBE mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00050FC4 or edi, esi
    c.ecx = c.ecx << 5u;  // 00050FC6 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00050FC9 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 00050FCF add ecx, eax
    c.edi = Pop(c);  // 00050FD1 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00050FD2 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00050FD9 pop esi
    return Ret(c);  // 00050FDA ret
loc_00050FDB:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 00050FDE jnl 0x00050FE9
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00050FE0 mov esi, [eax*4+0x8314F8]
        goto loc_00050FBE;  // 00050FE7 jmp 0x00050FBE
    }
    if (c.eax == 0x1Cu) {  // 00050FEC jnz 0x00050FF8
        Push(c, c.edx);  // 00050FEE push edx
        Push(c, c.ecx);  // 00050FEF push ecx
        CallAt(c, 0x003E8A20, 0x00050FF5);  // 00050FF0 call 0x003E8A20
        c.edi = Pop(c);  // 00050FF5 pop edi
        c.esi = Pop(c);  // 00050FF6 pop esi
        return Ret(c);  // 00050FF7 ret
    }
    if (c.eax == 0x1Du) {  // 00050FFB jnz 0x00051007
        Push(c, c.edx);  // 00050FFD push edx
        Push(c, c.ecx);  // 00050FFE push ecx
        CallAt(c, 0x003E8BA0, 0x00051004);  // 00050FFF call 0x003E8BA0
        c.edi = Pop(c);  // 00051004 pop edi
        c.esi = Pop(c);  // 00051005 pop esi
        return Ret(c);  // 00051006 ret
    }
    if (c.eax == 0x1Eu) {  // 0005100A jnz 0x00051016
        Push(c, c.edx);  // 0005100C push edx
        Push(c, c.ecx);  // 0005100D push ecx
        CallAt(c, 0x003E8BF0, 0x00051013);  // 0005100E call 0x003E8BF0
        c.edi = Pop(c);  // 00051013 pop edi
        c.esi = Pop(c);  // 00051014 pop esi
        return Ret(c);  // 00051015 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00051019 jnle 0x00051023
        Push(c, c.edx);  // 0005101B push edx
        Push(c, c.eax);  // 0005101C push eax
        Push(c, c.ecx);  // 0005101D push ecx
        CallAt(c, 0x003E8B30, 0x00051023);  // 0005101E call 0x003E8B30
    }
    c.edi = Pop(c);  // 00051023 pop edi
    c.esi = Pop(c);  // 00051024 pop esi
    return Ret(c);  // 00051025 ret
}

// Func_00051030 (00051030): not in the symbol list
void Func_00051030(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00051030 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00051036 jnz 0x0005103D
        return Jump(c, 0x003E7440);  // 00051038 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0005103D shl eax, 0x02
    Push(c, c.eax);  // 00051040 push eax
    CallAt(c, 0x003E7490, 0x00051046);  // 00051041 call 0x003E7490
    return Ret(c);  // 00051046 ret
}

// Func_000517D0 (000517D0): not in the symbol list
void Func_000517D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 000517D3 push esi
    Push(c, c.edi);  // 000517D4 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_000517FB;  // 000517D5 jnl 0x000517FB
    c.esi = 0x1u;  // 000517D7 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 000517DC shl esi, cl
loc_000517DE:
    c.edi = R32(0x3F8320u);  // 000517DE mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 000517E4 or edi, esi
    c.ecx = c.ecx << 5u;  // 000517E6 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 000517E9 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 000517EF add ecx, eax
    c.edi = Pop(c);  // 000517F1 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 000517F2 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 000517F9 pop esi
    return Ret(c);  // 000517FA ret
loc_000517FB:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 000517FE jnl 0x00051809
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00051800 mov esi, [eax*4+0x8314F8]
        goto loc_000517DE;  // 00051807 jmp 0x000517DE
    }
    if (c.eax == 0x1Cu) {  // 0005180C jnz 0x00051818
        Push(c, c.edx);  // 0005180E push edx
        Push(c, c.ecx);  // 0005180F push ecx
        CallAt(c, 0x003E8A20, 0x00051815);  // 00051810 call 0x003E8A20
        c.edi = Pop(c);  // 00051815 pop edi
        c.esi = Pop(c);  // 00051816 pop esi
        return Ret(c);  // 00051817 ret
    }
    if (c.eax == 0x1Du) {  // 0005181B jnz 0x00051827
        Push(c, c.edx);  // 0005181D push edx
        Push(c, c.ecx);  // 0005181E push ecx
        CallAt(c, 0x003E8BA0, 0x00051824);  // 0005181F call 0x003E8BA0
        c.edi = Pop(c);  // 00051824 pop edi
        c.esi = Pop(c);  // 00051825 pop esi
        return Ret(c);  // 00051826 ret
    }
    if (c.eax == 0x1Eu) {  // 0005182A jnz 0x00051836
        Push(c, c.edx);  // 0005182C push edx
        Push(c, c.ecx);  // 0005182D push ecx
        CallAt(c, 0x003E8BF0, 0x00051833);  // 0005182E call 0x003E8BF0
        c.edi = Pop(c);  // 00051833 pop edi
        c.esi = Pop(c);  // 00051834 pop esi
        return Ret(c);  // 00051835 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00051839 jnle 0x00051843
        Push(c, c.edx);  // 0005183B push edx
        Push(c, c.eax);  // 0005183C push eax
        Push(c, c.ecx);  // 0005183D push ecx
        CallAt(c, 0x003E8B30, 0x00051843);  // 0005183E call 0x003E8B30
    }
    c.edi = Pop(c);  // 00051843 pop edi
    c.esi = Pop(c);  // 00051844 pop esi
    return Ret(c);  // 00051845 ret
}

// Func_00051850 (00051850): not in the symbol list
void Func_00051850(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00051850 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00051856 jnz 0x0005185D
        return Jump(c, 0x003E7440);  // 00051858 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0005185D shl eax, 0x02
    Push(c, c.eax);  // 00051860 push eax
    CallAt(c, 0x003E7490, 0x00051866);  // 00051861 call 0x003E7490
    return Ret(c);  // 00051866 ret
}

// Func_00052A30 (00052A30): not in the symbol list
void Func_00052A30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00052A33 push esi
    Push(c, c.edi);  // 00052A34 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00052A5B;  // 00052A35 jnl 0x00052A5B
    c.esi = 0x1u;  // 00052A37 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 00052A3C shl esi, cl
loc_00052A3E:
    c.edi = R32(0x3F8320u);  // 00052A3E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00052A44 or edi, esi
    c.ecx = c.ecx << 5u;  // 00052A46 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00052A49 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 00052A4F add ecx, eax
    c.edi = Pop(c);  // 00052A51 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00052A52 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00052A59 pop esi
    return Ret(c);  // 00052A5A ret
loc_00052A5B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 00052A5E jnl 0x00052A69
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00052A60 mov esi, [eax*4+0x8314F8]
        goto loc_00052A3E;  // 00052A67 jmp 0x00052A3E
    }
    if (c.eax == 0x1Cu) {  // 00052A6C jnz 0x00052A78
        Push(c, c.edx);  // 00052A6E push edx
        Push(c, c.ecx);  // 00052A6F push ecx
        CallAt(c, 0x003E8A20, 0x00052A75);  // 00052A70 call 0x003E8A20
        c.edi = Pop(c);  // 00052A75 pop edi
        c.esi = Pop(c);  // 00052A76 pop esi
        return Ret(c);  // 00052A77 ret
    }
    if (c.eax == 0x1Du) {  // 00052A7B jnz 0x00052A87
        Push(c, c.edx);  // 00052A7D push edx
        Push(c, c.ecx);  // 00052A7E push ecx
        CallAt(c, 0x003E8BA0, 0x00052A84);  // 00052A7F call 0x003E8BA0
        c.edi = Pop(c);  // 00052A84 pop edi
        c.esi = Pop(c);  // 00052A85 pop esi
        return Ret(c);  // 00052A86 ret
    }
    if (c.eax == 0x1Eu) {  // 00052A8A jnz 0x00052A96
        Push(c, c.edx);  // 00052A8C push edx
        Push(c, c.ecx);  // 00052A8D push ecx
        CallAt(c, 0x003E8BF0, 0x00052A93);  // 00052A8E call 0x003E8BF0
        c.edi = Pop(c);  // 00052A93 pop edi
        c.esi = Pop(c);  // 00052A94 pop esi
        return Ret(c);  // 00052A95 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00052A99 jnle 0x00052AA3
        Push(c, c.edx);  // 00052A9B push edx
        Push(c, c.eax);  // 00052A9C push eax
        Push(c, c.ecx);  // 00052A9D push ecx
        CallAt(c, 0x003E8B30, 0x00052AA3);  // 00052A9E call 0x003E8B30
    }
    c.edi = Pop(c);  // 00052AA3 pop edi
    c.esi = Pop(c);  // 00052AA4 pop esi
    return Ret(c);  // 00052AA5 ret
}

// Func_00052AB0 (00052AB0): not in the symbol list
void Func_00052AB0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00052AB0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00052AB6 jnz 0x00052ABD
        return Jump(c, 0x003E7440);  // 00052AB8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 00052ABD shl eax, 0x02
    Push(c, c.eax);  // 00052AC0 push eax
    CallAt(c, 0x003E7490, 0x00052AC6);  // 00052AC1 call 0x003E7490
    return Ret(c);  // 00052AC6 ret
}

// Func_00053100 (00053100): not in the symbol list
void Func_00053100(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00053103 push esi
    Push(c, c.edi);  // 00053104 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0005312B;  // 00053105 jnl 0x0005312B
    c.esi = 0x1u;  // 00053107 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0005310C shl esi, cl
loc_0005310E:
    c.edi = R32(0x3F8320u);  // 0005310E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00053114 or edi, esi
    c.ecx = c.ecx << 5u;  // 00053116 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00053119 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0005311F add ecx, eax
    c.edi = Pop(c);  // 00053121 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00053122 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00053129 pop esi
    return Ret(c);  // 0005312A ret
loc_0005312B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0005312E jnl 0x00053139
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00053130 mov esi, [eax*4+0x8314F8]
        goto loc_0005310E;  // 00053137 jmp 0x0005310E
    }
    if (c.eax == 0x1Cu) {  // 0005313C jnz 0x00053148
        Push(c, c.edx);  // 0005313E push edx
        Push(c, c.ecx);  // 0005313F push ecx
        CallAt(c, 0x003E8A20, 0x00053145);  // 00053140 call 0x003E8A20
        c.edi = Pop(c);  // 00053145 pop edi
        c.esi = Pop(c);  // 00053146 pop esi
        return Ret(c);  // 00053147 ret
    }
    if (c.eax == 0x1Du) {  // 0005314B jnz 0x00053157
        Push(c, c.edx);  // 0005314D push edx
        Push(c, c.ecx);  // 0005314E push ecx
        CallAt(c, 0x003E8BA0, 0x00053154);  // 0005314F call 0x003E8BA0
        c.edi = Pop(c);  // 00053154 pop edi
        c.esi = Pop(c);  // 00053155 pop esi
        return Ret(c);  // 00053156 ret
    }
    if (c.eax == 0x1Eu) {  // 0005315A jnz 0x00053166
        Push(c, c.edx);  // 0005315C push edx
        Push(c, c.ecx);  // 0005315D push ecx
        CallAt(c, 0x003E8BF0, 0x00053163);  // 0005315E call 0x003E8BF0
        c.edi = Pop(c);  // 00053163 pop edi
        c.esi = Pop(c);  // 00053164 pop esi
        return Ret(c);  // 00053165 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00053169 jnle 0x00053173
        Push(c, c.edx);  // 0005316B push edx
        Push(c, c.eax);  // 0005316C push eax
        Push(c, c.ecx);  // 0005316D push ecx
        CallAt(c, 0x003E8B30, 0x00053173);  // 0005316E call 0x003E8B30
    }
    c.edi = Pop(c);  // 00053173 pop edi
    c.esi = Pop(c);  // 00053174 pop esi
    return Ret(c);  // 00053175 ret
}

// Func_00053180 (00053180): not in the symbol list
void Func_00053180(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00053180 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00053186 jnz 0x0005318D
        return Jump(c, 0x003E7440);  // 00053188 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0005318D shl eax, 0x02
    Push(c, c.eax);  // 00053190 push eax
    CallAt(c, 0x003E7490, 0x00053196);  // 00053191 call 0x003E7490
    return Ret(c);  // 00053196 ret
}

// Func_00054280 (00054280): not in the symbol list
void Func_00054280(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00054283 push esi
    Push(c, c.edi);  // 00054284 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_000542AB;  // 00054285 jnl 0x000542AB
    c.esi = 0x1u;  // 00054287 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0005428C shl esi, cl
loc_0005428E:
    c.edi = R32(0x3F8320u);  // 0005428E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00054294 or edi, esi
    c.ecx = c.ecx << 5u;  // 00054296 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00054299 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0005429F add ecx, eax
    c.edi = Pop(c);  // 000542A1 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 000542A2 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 000542A9 pop esi
    return Ret(c);  // 000542AA ret
loc_000542AB:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 000542AE jnl 0x000542B9
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 000542B0 mov esi, [eax*4+0x8314F8]
        goto loc_0005428E;  // 000542B7 jmp 0x0005428E
    }
    if (c.eax == 0x1Cu) {  // 000542BC jnz 0x000542C8
        Push(c, c.edx);  // 000542BE push edx
        Push(c, c.ecx);  // 000542BF push ecx
        CallAt(c, 0x003E8A20, 0x000542C5);  // 000542C0 call 0x003E8A20
        c.edi = Pop(c);  // 000542C5 pop edi
        c.esi = Pop(c);  // 000542C6 pop esi
        return Ret(c);  // 000542C7 ret
    }
    if (c.eax == 0x1Du) {  // 000542CB jnz 0x000542D7
        Push(c, c.edx);  // 000542CD push edx
        Push(c, c.ecx);  // 000542CE push ecx
        CallAt(c, 0x003E8BA0, 0x000542D4);  // 000542CF call 0x003E8BA0
        c.edi = Pop(c);  // 000542D4 pop edi
        c.esi = Pop(c);  // 000542D5 pop esi
        return Ret(c);  // 000542D6 ret
    }
    if (c.eax == 0x1Eu) {  // 000542DA jnz 0x000542E6
        Push(c, c.edx);  // 000542DC push edx
        Push(c, c.ecx);  // 000542DD push ecx
        CallAt(c, 0x003E8BF0, 0x000542E3);  // 000542DE call 0x003E8BF0
        c.edi = Pop(c);  // 000542E3 pop edi
        c.esi = Pop(c);  // 000542E4 pop esi
        return Ret(c);  // 000542E5 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 000542E9 jnle 0x000542F3
        Push(c, c.edx);  // 000542EB push edx
        Push(c, c.eax);  // 000542EC push eax
        Push(c, c.ecx);  // 000542ED push ecx
        CallAt(c, 0x003E8B30, 0x000542F3);  // 000542EE call 0x003E8B30
    }
    c.edi = Pop(c);  // 000542F3 pop edi
    c.esi = Pop(c);  // 000542F4 pop esi
    return Ret(c);  // 000542F5 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00045590) { decomp::exact::Func_00045590(ctx); }
DECOMP_FUNC(00046850) { decomp::exact::Func_00046850(ctx); }
DECOMP_FUNC(000478F0) { decomp::exact::Func_000478F0(ctx); }
DECOMP_FUNC(00047970) { decomp::exact::Func_00047970(ctx); }
DECOMP_FUNC(00048860) { decomp::exact::Func_00048860(ctx); }
DECOMP_FUNC(000488E0) { decomp::exact::Func_000488E0(ctx); }
DECOMP_FUNC(0004ABC0) { decomp::exact::Func_0004ABC0(ctx); }
DECOMP_FUNC(0004AC40) { decomp::exact::Func_0004AC40(ctx); }
DECOMP_FUNC(0004B340) { decomp::exact::Func_0004B340(ctx); }
DECOMP_FUNC(0004B3C0) { decomp::exact::Func_0004B3C0(ctx); }
DECOMP_FUNC(0004BB00) { decomp::exact::Func_0004BB00(ctx); }
DECOMP_FUNC(0004BB80) { decomp::exact::Func_0004BB80(ctx); }
DECOMP_FUNC(0004C240) { decomp::exact::Func_0004C240(ctx); }
DECOMP_FUNC(0004C2C0) { decomp::exact::Func_0004C2C0(ctx); }
DECOMP_FUNC(0004C9B0) { decomp::exact::Func_0004C9B0(ctx); }
DECOMP_FUNC(0004CA30) { decomp::exact::Func_0004CA30(ctx); }
DECOMP_FUNC(0004D340) { decomp::exact::Func_0004D340(ctx); }
DECOMP_FUNC(0004D3C0) { decomp::exact::Func_0004D3C0(ctx); }
DECOMP_FUNC(0004DB40) { decomp::exact::Func_0004DB40(ctx); }
DECOMP_FUNC(0004DBC0) { decomp::exact::Func_0004DBC0(ctx); }
DECOMP_FUNC(0004E230) { decomp::exact::Func_0004E230(ctx); }
DECOMP_FUNC(0004E2B0) { decomp::exact::Func_0004E2B0(ctx); }
DECOMP_FUNC(0004EE10) { decomp::exact::Func_0004EE10(ctx); }
DECOMP_FUNC(0004EE90) { decomp::exact::Func_0004EE90(ctx); }
DECOMP_FUNC(000508B0) { decomp::exact::Func_000508B0(ctx); }
DECOMP_FUNC(00050FB0) { decomp::exact::Func_00050FB0(ctx); }
DECOMP_FUNC(00051030) { decomp::exact::Func_00051030(ctx); }
DECOMP_FUNC(000517D0) { decomp::exact::Func_000517D0(ctx); }
DECOMP_FUNC(00051850) { decomp::exact::Func_00051850(ctx); }
DECOMP_FUNC(00052A30) { decomp::exact::Func_00052A30(ctx); }
DECOMP_FUNC(00052AB0) { decomp::exact::Func_00052AB0(ctx); }
DECOMP_FUNC(00053100) { decomp::exact::Func_00053100(ctx); }
DECOMP_FUNC(00053180) { decomp::exact::Func_00053180(ctx); }
DECOMP_FUNC(00054280) { decomp::exact::Func_00054280(ctx); }
