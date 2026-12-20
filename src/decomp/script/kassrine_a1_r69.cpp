// script / KASSRINE mission section, agent 1 round 69: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_ObjectiveByIndex (00532F00): runs the script interface's objective call for an objective number, or prints OBJECTIVE ERROR; the texts OBJECTIVE ERROR; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9222C4, 0x9222C0; an SEH frame
void BroLvl_kasserine_ObjectiveByIndex(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00532F00 push 0xFFFFFFFF
    Push(c, 0x349898u);  // 00532F02 push 0x349898
    c.eax = R32(c.fs_base);  // 00532F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00532F0D push eax
    W32(c.fs_base, c.esp);  // 00532F0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00532F15 push ecx
    c.eax = R32(c.esp + 0x18u);  // 00532F16 mov eax, [esp+0x18]
    c.ecx = 0u;  // 00532F1A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 00532F1E setl cl
    Push(c, c.esi);  // 00532F21 push esi
    c.esi = R32(c.esp + 0x18u);  // 00532F22 mov esi, [esp+0x18]
    if (c.ecx == 0) goto loc_005330BF;  // 00532F28 jz 0x005330BF
    if (c.esi > 0x9u) goto loc_00533092;  // 00532F31 jnbe 0x00533092
    switch (R32(c.esi * 4 + 0x53335Cu)) {  // 00532F37 jmp [esi*4+0x53335C]
    case 0x532F3Eu: goto loc_00532F3E;
    case 0x532F60u: goto loc_00532F60;
    case 0x532F82u: goto loc_00532F82;
    case 0x532FA4u: goto loc_00532FA4;
    case 0x532FC6u: goto loc_00532FC6;
    case 0x532FE8u: goto loc_00532FE8;
    case 0x53300Au: goto loc_0053300A;
    case 0x53302Cu: goto loc_0053302C;
    case 0x53304Eu: goto loc_0053304E;
    case 0x533070u: goto loc_00533070;
    default: return Jump(c, R32(c.esi * 4 + 0x53335Cu));
    }
loc_00532F3E:
    Push(c, 0x0u);  // 00532F3E push 0x00
    Push(c, 0xA1219534u);  // 00532F40 push 0xA1219534
    Push(c, 0x0u);  // 00532F45 push 0x00
    CallAt(c, R32(0x9222C4u), 0x00532F4D);  // 00532F47 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00532F4D add esp, 0x0C
    c.esi = Pop(c);  // 00532F50 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00532F51 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00532F55 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00532F5C add esp, 0x10
    return Ret(c);  // 00532F5F ret
loc_00532F60:
    Push(c, 0x0u);  // 00532F60 push 0x00
    Push(c, 0xA1219535u);  // 00532F62 push 0xA1219535
    Push(c, 0x1u);  // 00532F67 push 0x01
    CallAt(c, R32(0x9222C4u), 0x00532F6F);  // 00532F69 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00532F6F add esp, 0x0C
    c.esi = Pop(c);  // 00532F72 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00532F73 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00532F77 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00532F7E add esp, 0x10
    return Ret(c);  // 00532F81 ret
loc_00532F82:
    Push(c, 0x0u);  // 00532F82 push 0x00
    Push(c, 0xA1219536u);  // 00532F84 push 0xA1219536
    Push(c, 0x2u);  // 00532F89 push 0x02
    CallAt(c, R32(0x9222C4u), 0x00532F91);  // 00532F8B call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00532F91 add esp, 0x0C
    c.esi = Pop(c);  // 00532F94 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00532F95 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00532F99 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00532FA0 add esp, 0x10
    return Ret(c);  // 00532FA3 ret
loc_00532FA4:
    Push(c, 0x0u);  // 00532FA4 push 0x00
    Push(c, 0xA1219537u);  // 00532FA6 push 0xA1219537
    Push(c, 0x3u);  // 00532FAB push 0x03
    CallAt(c, R32(0x9222C4u), 0x00532FB3);  // 00532FAD call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00532FB3 add esp, 0x0C
    c.esi = Pop(c);  // 00532FB6 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00532FB7 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00532FBB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00532FC2 add esp, 0x10
    return Ret(c);  // 00532FC5 ret
loc_00532FC6:
    Push(c, 0x0u);  // 00532FC6 push 0x00
    Push(c, 0xA1219530u);  // 00532FC8 push 0xA1219530
    Push(c, 0x4u);  // 00532FCD push 0x04
    CallAt(c, R32(0x9222C4u), 0x00532FD5);  // 00532FCF call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00532FD5 add esp, 0x0C
    c.esi = Pop(c);  // 00532FD8 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00532FD9 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00532FDD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00532FE4 add esp, 0x10
    return Ret(c);  // 00532FE7 ret
loc_00532FE8:
    Push(c, 0x0u);  // 00532FE8 push 0x00
    Push(c, 0xA1219531u);  // 00532FEA push 0xA1219531
    Push(c, 0x5u);  // 00532FEF push 0x05
    CallAt(c, R32(0x9222C4u), 0x00532FF7);  // 00532FF1 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00532FF7 add esp, 0x0C
    c.esi = Pop(c);  // 00532FFA pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00532FFB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00532FFF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00533006 add esp, 0x10
    return Ret(c);  // 00533009 ret
loc_0053300A:
    Push(c, 0x0u);  // 0053300A push 0x00
    Push(c, 0xA1219532u);  // 0053300C push 0xA1219532
    Push(c, 0x6u);  // 00533011 push 0x06
    CallAt(c, R32(0x9222C4u), 0x00533019);  // 00533013 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00533019 add esp, 0x0C
    c.esi = Pop(c);  // 0053301C pop esi
    c.ecx = R32(c.esp + 0x4u);  // 0053301D mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00533021 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00533028 add esp, 0x10
    return Ret(c);  // 0053302B ret
loc_0053302C:
    Push(c, 0x0u);  // 0053302C push 0x00
    Push(c, 0xA1219533u);  // 0053302E push 0xA1219533
    Push(c, 0x7u);  // 00533033 push 0x07
    CallAt(c, R32(0x9222C4u), 0x0053303B);  // 00533035 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0053303B add esp, 0x0C
    c.esi = Pop(c);  // 0053303E pop esi
    c.ecx = R32(c.esp + 0x4u);  // 0053303F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00533043 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0053304A add esp, 0x10
    return Ret(c);  // 0053304D ret
loc_0053304E:
    Push(c, 0x0u);  // 0053304E push 0x00
    Push(c, 0xA121953Cu);  // 00533050 push 0xA121953C
    Push(c, 0x8u);  // 00533055 push 0x08
    CallAt(c, R32(0x9222C4u), 0x0053305D);  // 00533057 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0053305D add esp, 0x0C
    c.esi = Pop(c);  // 00533060 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00533061 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00533065 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0053306C add esp, 0x10
    return Ret(c);  // 0053306F ret
loc_00533070:
    Push(c, 0x0u);  // 00533070 push 0x00
    Push(c, 0xA121953Du);  // 00533072 push 0xA121953D
    Push(c, 0x9u);  // 00533077 push 0x09
    CallAt(c, R32(0x9222C4u), 0x0053307F);  // 00533079 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 0053307F add esp, 0x0C
    c.esi = Pop(c);  // 00533082 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00533083 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00533087 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0053308E add esp, 0x10
    return Ret(c);  // 00533091 ret
loc_00533092:
    Push(c, 0x802538u);  // 00533092 push 0x802538
    c.ecx = c.esp + 0x20u;  // 00533097 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005330A0);  // 0053309B call 0x0011EB50
    Push(c, 0x0u);  // 005330A0 push 0x00
    c.eax = c.esp + 0x20u;  // 005330A2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005330A6 push eax
    Push(c, c.esi);  // 005330A7 push esi
    W32(c.esp + 0x1Cu, 0x0u);  // 005330A8 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9222C0u), 0x005330B6);  // 005330B0 call [0x009222C0]
    c.ecx = c.esp + 0x28u;  // 005330B6 lea ecx, [esp+0x28]
    goto loc_0053333A;  // 005330BA jmp 0x0053333A
loc_005330BF:
    c.ecx = c.esi - 0x1u;  // 005330BF lea ecx, [esi-0x01]
    if (c.ecx > 0x8u) goto loc_00533312;  // 005330C5 jnbe 0x00533312
    switch (R32(c.ecx * 4 + 0x533384u)) {  // 005330CB jmp [ecx*4+0x533384]
    case 0x5330D2u: goto loc_005330D2;
    case 0x533116u: goto loc_00533116;
    case 0x53315Au: goto loc_0053315A;
    case 0x53317Bu: goto loc_0053317B;
    case 0x53323Bu: goto loc_0053323B;
    case 0x533312u: goto loc_00533312;
    case 0x53325Cu: goto loc_0053325C;
    case 0x5332F1u: goto loc_005332F1;
    default: return Jump(c, R32(c.ecx * 4 + 0x533384u));
    }
loc_005330D2:
    ua = c.eax;
    Push(c, 0x0u);  // 005330D4 push 0x00
    if (ua == 0) {  // 005330D6 jnz 0x005330F7
        Push(c, 0xB0664B71u);  // 005330D8 push 0xB0664B71
        Push(c, c.esi);  // 005330DD push esi
        CallAt(c, R32(0x9222C4u), 0x005330E4);  // 005330DE call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 005330E4 add esp, 0x0C
        c.esi = Pop(c);  // 005330E7 pop esi
        c.ecx = R32(c.esp + 0x4u);  // 005330E8 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 005330EC mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 005330F3 add esp, 0x10
        return Ret(c);  // 005330F6 ret
    }
    Push(c, 0xB0664B70u);  // 005330F7 push 0xB0664B70
    Push(c, c.esi);  // 005330FC push esi
    CallAt(c, R32(0x9222C4u), 0x00533103);  // 005330FD call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00533103 add esp, 0x0C
    c.esi = Pop(c);  // 00533106 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00533107 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053310B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00533112 add esp, 0x10
    return Ret(c);  // 00533115 ret
loc_00533116:
    ua = c.eax;
    Push(c, 0x0u);  // 00533118 push 0x00
    if (ua == 0) {  // 0053311A jnz 0x0053313B
        Push(c, 0xB0662B71u);  // 0053311C push 0xB0662B71
        Push(c, c.esi);  // 00533121 push esi
        CallAt(c, R32(0x9222C4u), 0x00533128);  // 00533122 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 00533128 add esp, 0x0C
        c.esi = Pop(c);  // 0053312B pop esi
        c.ecx = R32(c.esp + 0x4u);  // 0053312C mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 00533130 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 00533137 add esp, 0x10
        return Ret(c);  // 0053313A ret
    }
    Push(c, 0xB0662B70u);  // 0053313B push 0xB0662B70
    Push(c, c.esi);  // 00533140 push esi
    CallAt(c, R32(0x9222C4u), 0x00533147);  // 00533141 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00533147 add esp, 0x0C
    c.esi = Pop(c);  // 0053314A pop esi
    c.ecx = R32(c.esp + 0x4u);  // 0053314B mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053314F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00533156 add esp, 0x10
    return Ret(c);  // 00533159 ret
loc_0053315A:
    Push(c, 0x0u);  // 0053315A push 0x00
    Push(c, 0xB0660B71u);  // 0053315C push 0xB0660B71
    Push(c, c.esi);  // 00533161 push esi
    CallAt(c, R32(0x9222C4u), 0x00533168);  // 00533162 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00533168 add esp, 0x0C
    c.esi = Pop(c);  // 0053316B pop esi
    c.ecx = R32(c.esp + 0x4u);  // 0053316C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00533170 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00533177 add esp, 0x10
    return Ret(c);  // 0053317A ret
loc_0053317B:
    if (c.eax == 0) {  // 0053317D jnz 0x0053319F
        Push(c, c.eax);  // 0053317F push eax
        Push(c, 0xB066EB71u);  // 00533180 push 0xB066EB71
        Push(c, c.esi);  // 00533185 push esi
        CallAt(c, R32(0x9222C4u), 0x0053318C);  // 00533186 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 0053318C add esp, 0x0C
        c.esi = Pop(c);  // 0053318F pop esi
        c.ecx = R32(c.esp + 0x4u);  // 00533190 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 00533194 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 0053319B add esp, 0x10
        return Ret(c);  // 0053319E ret
    }
    if (c.eax == 0x1u) {  // 005331A2 jnz 0x005331C5
        Push(c, 0x0u);  // 005331A4 push 0x00
        Push(c, 0xB066EB70u);  // 005331A6 push 0xB066EB70
        Push(c, c.esi);  // 005331AB push esi
        CallAt(c, R32(0x9222C4u), 0x005331B2);  // 005331AC call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 005331B2 add esp, 0x0C
        c.esi = Pop(c);  // 005331B5 pop esi
        c.ecx = R32(c.esp + 0x4u);  // 005331B6 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 005331BA mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 005331C1 add esp, 0x10
        return Ret(c);  // 005331C4 ret
    }
    if (c.eax == 0x2u) {  // 005331C8 jnz 0x005331EB
        Push(c, 0x0u);  // 005331CA push 0x00
        Push(c, 0xB066EB73u);  // 005331CC push 0xB066EB73
        Push(c, c.esi);  // 005331D1 push esi
        CallAt(c, R32(0x9222C4u), 0x005331D8);  // 005331D2 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 005331D8 add esp, 0x0C
        c.esi = Pop(c);  // 005331DB pop esi
        c.ecx = R32(c.esp + 0x4u);  // 005331DC mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 005331E0 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 005331E7 add esp, 0x10
        return Ret(c);  // 005331EA ret
    }
    if (c.eax == 0x3u) {  // 005331EE jnz 0x00533211
        Push(c, 0x0u);  // 005331F0 push 0x00
        Push(c, 0xB066EB72u);  // 005331F2 push 0xB066EB72
        Push(c, c.esi);  // 005331F7 push esi
        CallAt(c, R32(0x9222C4u), 0x005331FE);  // 005331F8 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 005331FE add esp, 0x0C
        c.esi = Pop(c);  // 00533201 pop esi
        c.ecx = R32(c.esp + 0x4u);  // 00533202 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 00533206 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 0053320D add esp, 0x10
        return Ret(c);  // 00533210 ret
    }
    if (c.eax != 0x4u) goto loc_0053334A;  // 00533214 jnz 0x0053334A
    Push(c, 0x0u);  // 0053321A push 0x00
    Push(c, 0xB066EB75u);  // 0053321C push 0xB066EB75
    Push(c, c.esi);  // 00533221 push esi
    CallAt(c, R32(0x9222C4u), 0x00533228);  // 00533222 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00533228 add esp, 0x0C
    c.esi = Pop(c);  // 0053322B pop esi
    c.ecx = R32(c.esp + 0x4u);  // 0053322C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00533230 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00533237 add esp, 0x10
    return Ret(c);  // 0053323A ret
loc_0053323B:
    Push(c, 0x0u);  // 0053323B push 0x00
    Push(c, 0xB066CB71u);  // 0053323D push 0xB066CB71
    Push(c, c.esi);  // 00533242 push esi
    CallAt(c, R32(0x9222C4u), 0x00533249);  // 00533243 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00533249 add esp, 0x0C
    c.esi = Pop(c);  // 0053324C pop esi
    c.ecx = R32(c.esp + 0x4u);  // 0053324D mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00533251 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00533258 add esp, 0x10
    return Ret(c);  // 0053325B ret
loc_0053325C:
    if (int32_t(c.eax) < int32_t(0x2u)) {  // 0053325F jnl 0x00533282
        Push(c, 0x0u);  // 00533261 push 0x00
        Push(c, 0xB0668B71u);  // 00533263 push 0xB0668B71
        Push(c, c.esi);  // 00533268 push esi
        CallAt(c, R32(0x9222C4u), 0x0053326F);  // 00533269 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 0053326F add esp, 0x0C
        c.esi = Pop(c);  // 00533272 pop esi
        c.ecx = R32(c.esp + 0x4u);  // 00533273 mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 00533277 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 0053327E add esp, 0x10
        return Ret(c);  // 00533281 ret
    }
    if (c.eax != 0x02u) goto loc_005332A5;  // 00533282 jnz 0x005332A5 (reached only from 0053325F jnl 0x00533282 after cmp eax, 0x02)
    Push(c, 0x0u);  // 00533284 push 0x00
    Push(c, 0xB0668B73u);  // 00533286 push 0xB0668B73
    Push(c, c.esi);  // 0053328B push esi
    CallAt(c, R32(0x9222C4u), 0x00533292);  // 0053328C call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00533292 add esp, 0x0C
    c.esi = Pop(c);  // 00533295 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00533296 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053329A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005332A1 add esp, 0x10
    return Ret(c);  // 005332A4 ret
loc_005332A5:
    if (c.eax == 0x3u) {  // 005332A8 jnz 0x005332CB
        Push(c, 0x0u);  // 005332AA push 0x00
        Push(c, 0xB0668B72u);  // 005332AC push 0xB0668B72
        Push(c, c.esi);  // 005332B1 push esi
        CallAt(c, R32(0x9222C4u), 0x005332B8);  // 005332B2 call [0x009222C4]
        c.esp = c.esp + 0xCu;  // 005332B8 add esp, 0x0C
        c.esi = Pop(c);  // 005332BB pop esi
        c.ecx = R32(c.esp + 0x4u);  // 005332BC mov ecx, [esp+0x04]
        W32(c.fs_base, c.ecx);  // 005332C0 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x10u;  // 005332C7 add esp, 0x10
        return Ret(c);  // 005332CA ret
    }
    if (c.eax != 0x4u) goto loc_0053334A;  // 005332CE jnz 0x0053334A
    Push(c, 0x0u);  // 005332D0 push 0x00
    Push(c, 0xB0668B75u);  // 005332D2 push 0xB0668B75
    Push(c, c.esi);  // 005332D7 push esi
    CallAt(c, R32(0x9222C4u), 0x005332DE);  // 005332D8 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 005332DE add esp, 0x0C
    c.esi = Pop(c);  // 005332E1 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 005332E2 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005332E6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005332ED add esp, 0x10
    return Ret(c);  // 005332F0 ret
loc_005332F1:
    Push(c, 0x0u);  // 005332F1 push 0x00
    Push(c, 0xA121953Du);  // 005332F3 push 0xA121953D
    Push(c, c.esi);  // 005332F8 push esi
    CallAt(c, R32(0x9222C4u), 0x005332FF);  // 005332F9 call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 005332FF add esp, 0x0C
    c.esi = Pop(c);  // 00533302 pop esi
    c.ecx = R32(c.esp + 0x4u);  // 00533303 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00533307 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0053330E add esp, 0x10
    return Ret(c);  // 00533311 ret
loc_00533312:
    Push(c, 0x802538u);  // 00533312 push 0x802538
    c.ecx = c.esp + 0x8u;  // 00533317 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00533320);  // 0053331B call 0x0011EB50
    Push(c, 0x0u);  // 00533320 push 0x00
    c.ecx = c.esp + 0x8u;  // 00533322 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00533326 push ecx
    Push(c, c.esi);  // 00533327 push esi
    W32(c.esp + 0x1Cu, 0x1u);  // 00533328 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9222C0u), 0x00533336);  // 00533330 call [0x009222C0]
    c.ecx = c.esp + 0x10u;  // 00533336 lea ecx, [esp+0x10]
loc_0053333A:
    c.esp = c.esp + 0xCu;  // 0053333A add esp, 0x0C
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0053333D mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053334A);  // 00533345 call 0x0011D640
loc_0053334A:
    c.ecx = R32(c.esp + 0x8u);  // 0053334A mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 0053334E pop esi
    W32(c.fs_base, c.ecx);  // 0053334F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00533356 add esp, 0x10
    return Ret(c);  // 00533359 ret
}

// BroLvl_kasserine_InitLevelHashTables (00550B90): fills the level object's hash maps (hash to value) and its entity-array map; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE
void BroLvl_kasserine_InitLevelHashTables(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00550B90 sub esp, 0x10
    c.ecx = R32(0x921E04u);  // 00550B93 mov ecx, [0x00921E04]
    Push(c, c.ebx);  // 00550B99 push ebx
    Push(c, c.ebp);  // 00550B9A push ebp
    Push(c, c.esi);  // 00550B9B push esi
    Push(c, c.edi);  // 00550B9C push edi
    c.eax = c.esp + 0x10u;  // 00550B9D lea eax, [esp+0x10]
    c.edi = 0xADC3B10Cu;  // 00550BA1 mov edi, 0xADC3B10C
    c.ebp = 0xC54429A9u;  // 00550BA6 mov ebp, 0xC54429A9
    Push(c, c.eax);  // 00550BAB push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550BAC add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 00550BB2 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebp);  // 00550BB6 mov [esp+0x14], ebp
    CallAt(c, 0x004641E0, 0x00550BBF);  // 00550BBA call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 00550BBF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00550BC3 push ecx
    c.esi = c.eax;  // 00550BC4 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00550BC6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00550BCA push edx
    c.ecx = c.esi;  // 00550BCB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00550BD2);  // 00550BCD call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00550BD2 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00550BD6 mov ecx, [esi+0x08]
    c.ebx = 0u;  // 00550BD9 xor ebx, ebx
    if (c.eax == c.ecx) {  // 00550BDD jnz 0x00550BFA
        c.eax = c.esp + 0x18u;  // 00550BDF lea eax, [esp+0x18]
        Push(c, c.eax);  // 00550BE3 push eax
        c.ecx = c.esp + 0x14u;  // 00550BE4 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00550BE8 push ecx
        c.ecx = c.esi;  // 00550BE9 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00550BEB mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebx);  // 00550BEF mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00550BF8);  // 00550BF3 call 0x004608A0
        c.eax = R32(c.eax);  // 00550BF8 mov eax, [eax]
    }
    c.edx = R32(0x8C8F1Cu);  // 00550BFA mov edx, [0x008C8F1C]
    W32(c.eax + 0xCu, c.edx);  // 00550C00 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00550C03 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x18u;  // 00550C09 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550C0D push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550C0E add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00550C14 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, 0x6833DF9u);  // 00550C18 mov dword ptr [esp+0x1C], 0x6833DF9
    CallAt(c, 0x004641E0, 0x00550C25);  // 00550C20 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00550C25 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00550C29 push ecx
    c.esi = c.eax;  // 00550C2A mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00550C2C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00550C30 push edx
    c.ecx = c.esi;  // 00550C31 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00550C38);  // 00550C33 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00550C38 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00550C3F jnz 0x00550C5C
        c.eax = c.esp + 0x18u;  // 00550C41 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00550C45 push eax
        c.ecx = c.esp + 0x14u;  // 00550C46 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00550C4A push ecx
        c.ecx = c.esi;  // 00550C4B mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00550C4D mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebx);  // 00550C51 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00550C5A);  // 00550C55 call 0x004608A0
        c.eax = R32(c.eax);  // 00550C5A mov eax, [eax]
    }
    c.edx = R32(0x8C8F4Cu);  // 00550C5C mov edx, [0x008C8F4C]
    W32(c.eax + 0xCu, c.edx);  // 00550C62 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00550C65 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x18u;  // 00550C6B lea eax, [esp+0x18]
    c.edi = 0xD4E0724Du;  // 00550C6F mov edi, 0xD4E0724D
    Push(c, c.eax);  // 00550C74 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550C75 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00550C7B mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00550C7F mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00550C88);  // 00550C83 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00550C88 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00550C8C push ecx
    c.esi = c.eax;  // 00550C8D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00550C8F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00550C93 push edx
    c.ecx = c.esi;  // 00550C94 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00550C9B);  // 00550C96 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00550C9B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00550CA2 jnz 0x00550CBF
        c.eax = c.esp + 0x18u;  // 00550CA4 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00550CA8 push eax
        c.ecx = c.esp + 0x14u;  // 00550CA9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00550CAD push ecx
        c.ecx = c.esi;  // 00550CAE mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00550CB0 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebx);  // 00550CB4 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00550CBD);  // 00550CB8 call 0x004608A0
        c.eax = R32(c.eax);  // 00550CBD mov eax, [eax]
    }
    c.edx = R32(0x8C8F10u);  // 00550CBF mov edx, [0x008C8F10]
    W32(c.eax + 0xCu, c.edx);  // 00550CC5 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00550CC8 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x18u;  // 00550CCE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550CD2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550CD3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00550CD9 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, 0x6833DF9u);  // 00550CDD mov dword ptr [esp+0x1C], 0x6833DF9
    CallAt(c, 0x004641E0, 0x00550CEA);  // 00550CE5 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00550CEA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00550CEE push ecx
    c.esi = c.eax;  // 00550CEF mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00550CF1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00550CF5 push edx
    c.ecx = c.esi;  // 00550CF6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00550CFD);  // 00550CF8 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00550CFD mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00550D04 jnz 0x00550D21
        c.eax = c.esp + 0x18u;  // 00550D06 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00550D0A push eax
        c.ecx = c.esp + 0x14u;  // 00550D0B lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00550D0F push ecx
        c.ecx = c.esi;  // 00550D10 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00550D12 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebx);  // 00550D16 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00550D1F);  // 00550D1A call 0x004608A0
        c.eax = R32(c.eax);  // 00550D1F mov eax, [eax]
    }
    c.edx = R32(0x8C8F40u);  // 00550D21 mov edx, [0x008C8F40]
    W32(c.eax + 0xCu, c.edx);  // 00550D27 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00550D2A mov ecx, [0x00921E04]
    c.eax = c.esp + 0x18u;  // 00550D30 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550D34 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550D35 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00550D3B mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, 0xCE66BCD9u);  // 00550D3F mov dword ptr [esp+0x1C], 0xCE66BCD9
    CallAt(c, 0x004641E0, 0x00550D4C);  // 00550D47 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00550D4C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00550D50 push ecx
    c.esi = c.eax;  // 00550D51 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00550D53 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00550D57 push edx
    c.ecx = c.esi;  // 00550D58 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00550D5F);  // 00550D5A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00550D5F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00550D66 jnz 0x00550D83
        c.eax = c.esp + 0x18u;  // 00550D68 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00550D6C push eax
        c.ecx = c.esp + 0x14u;  // 00550D6D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00550D71 push ecx
        c.ecx = c.esi;  // 00550D72 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00550D74 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebx);  // 00550D78 mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00550D81);  // 00550D7C call 0x004608A0
        c.eax = R32(c.eax);  // 00550D81 mov eax, [eax]
    }
    c.edx = R32(0x8C8EF8u);  // 00550D83 mov edx, [0x008C8EF8]
    W32(c.eax + 0xCu, c.edx);  // 00550D89 mov [eax+0x0C], edx
    c.ecx = R32(0x921E04u);  // 00550D8C mov ecx, [0x00921E04]
    c.eax = c.esp + 0x18u;  // 00550D92 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550D96 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00550D97 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00550D9D mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, 0x1C593687u);  // 00550DA1 mov dword ptr [esp+0x1C], 0x1C593687
    CallAt(c, 0x004641E0, 0x00550DAE);  // 00550DA9 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00550DAE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00550DB2 push ecx
    c.esi = c.eax;  // 00550DB3 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00550DB5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00550DB9 push edx
    c.ecx = c.esi;  // 00550DBA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00550DC1);  // 00550DBC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00550DC1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00550DC8 jnz 0x00550DE5
        c.eax = c.esp + 0x18u;  // 00550DCA lea eax, [esp+0x18]
        Push(c, c.eax);  // 00550DCE push eax
        c.ecx = c.esp + 0x14u;  // 00550DCF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00550DD3 push ecx
        c.ecx = c.esi;  // 00550DD4 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00550DD6 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebx);  // 00550DDA mov [esp+0x24], ebx
        CallAt(c, 0x004608A0, 0x00550DE3);  // 00550DDE call 0x004608A0
        c.eax = R32(c.eax);  // 00550DE3 mov eax, [eax]
    }
    c.edx = R32(0x8C8EE0u);  // 00550DE5 mov edx, [0x008C8EE0]
    W32(c.eax + 0xCu, c.edx);  // 00550DEB mov [eax+0x0C], edx
    c.eax = c.esp + 0x18u;  // 00550DEE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550DF2 push eax
    c.ecx = c.esp + 0x14u;  // 00550DF3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00550DF7 push ecx
    c.ecx = R32(0x921E04u);  // 00550DF8 mov ecx, [0x00921E04]
    c.edi = 0xDDC634C1u;  // 00550DFE mov edi, 0xDDC634C1
    c.ecx = c.ecx + 0x744u;  // 00550E03 add ecx, 0x744
    W32(c.esp + 0x20u, c.edi);  // 00550E09 mov [esp+0x20], edi
    W32(c.esp + 0x18u, c.ebp);  // 00550E0D mov [esp+0x18], ebp
    CallAt(c, 0x00464380, 0x00550E16);  // 00550E11 call 0x00464380
    c.ecx = c.eax;  // 00550E16 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00550E1D);  // 00550E18 call 0x004612F0
    c.esi = c.eax;  // 00550E1D mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00550E22 jnbe 0x00550E2F
        Push(c, 0x4u);  // 00550E24 push 0x04
        Push(c, 0x1u);  // 00550E26 push 0x01
        c.ecx = c.esi;  // 00550E28 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00550E2F);  // 00550E2A call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00550E2F mov esi, [esi]
    c.edx = R32(0x8C8F28u);  // 00550E31 mov edx, [0x008C8F28]
    c.eax = c.esp + 0x18u;  // 00550E37 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550E3B push eax
    c.ecx = c.esp + 0x14u;  // 00550E3C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00550E40 push ecx
    W32(c.esi, c.edx);  // 00550E41 mov [esi], edx
    c.ecx = R32(0x921E04u);  // 00550E43 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00550E49 add ecx, 0x744
    W32(c.esp + 0x20u, c.edi);  // 00550E4F mov [esp+0x20], edi
    W32(c.esp + 0x18u, 0x6833DF9u);  // 00550E53 mov dword ptr [esp+0x18], 0x6833DF9
    CallAt(c, 0x00464380, 0x00550E60);  // 00550E5B call 0x00464380
    c.ecx = c.eax;  // 00550E60 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00550E67);  // 00550E62 call 0x004612F0
    c.esi = c.eax;  // 00550E67 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00550E6C jnbe 0x00550E79
        Push(c, 0x4u);  // 00550E6E push 0x04
        Push(c, 0x1u);  // 00550E70 push 0x01
        c.ecx = c.esi;  // 00550E72 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00550E79);  // 00550E74 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00550E79 mov esi, [esi]
    c.edx = R32(0x8C8F58u);  // 00550E7B mov edx, [0x008C8F58]
    c.eax = c.esp + 0x18u;  // 00550E81 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550E85 push eax
    c.ecx = c.esp + 0x14u;  // 00550E86 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00550E8A push ecx
    W32(c.esi, c.edx);  // 00550E8B mov [esi], edx
    c.ecx = R32(0x921E04u);  // 00550E8D mov ecx, [0x00921E04]
    c.edi = 0x1C154u;  // 00550E93 mov edi, 0x1C154
    c.ecx = c.ecx + 0x744u;  // 00550E98 add ecx, 0x744
    W32(c.esp + 0x20u, c.edi);  // 00550E9E mov [esp+0x20], edi
    W32(c.esp + 0x18u, c.ebp);  // 00550EA2 mov [esp+0x18], ebp
    CallAt(c, 0x00464380, 0x00550EAB);  // 00550EA6 call 0x00464380
    c.ecx = c.eax;  // 00550EAB mov ecx, eax
    CallAt(c, 0x004612F0, 0x00550EB2);  // 00550EAD call 0x004612F0
    c.esi = c.eax;  // 00550EB2 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00550EB7 jnbe 0x00550EC4
        Push(c, 0x4u);  // 00550EB9 push 0x04
        Push(c, 0x1u);  // 00550EBB push 0x01
        c.ecx = c.esi;  // 00550EBD mov ecx, esi
        CallAt(c, 0x0045D480, 0x00550EC4);  // 00550EBF call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00550EC4 mov esi, [esi]
    c.edx = R32(0x8C8F34u);  // 00550EC6 mov edx, [0x008C8F34]
    c.eax = c.esp + 0x18u;  // 00550ECC lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550ED0 push eax
    c.ecx = c.esp + 0x14u;  // 00550ED1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00550ED5 push ecx
    W32(c.esi, c.edx);  // 00550ED6 mov [esi], edx
    c.ecx = R32(0x921E04u);  // 00550ED8 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00550EDE add ecx, 0x744
    W32(c.esp + 0x20u, c.edi);  // 00550EE4 mov [esp+0x20], edi
    W32(c.esp + 0x18u, 0x6833DF9u);  // 00550EE8 mov dword ptr [esp+0x18], 0x6833DF9
    CallAt(c, 0x00464380, 0x00550EF5);  // 00550EF0 call 0x00464380
    c.ecx = c.eax;  // 00550EF5 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00550EFC);  // 00550EF7 call 0x004612F0
    c.esi = c.eax;  // 00550EFC mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00550F01 jnbe 0x00550F0E
        Push(c, 0x4u);  // 00550F03 push 0x04
        Push(c, 0x1u);  // 00550F05 push 0x01
        c.ecx = c.esi;  // 00550F07 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00550F0E);  // 00550F09 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00550F0E mov esi, [esi]
    c.edx = R32(0x8C8F64u);  // 00550F10 mov edx, [0x008C8F64]
    c.eax = c.esp + 0x18u;  // 00550F16 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550F1A push eax
    c.ecx = c.esp + 0x14u;  // 00550F1B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00550F1F push ecx
    W32(c.esi, c.edx);  // 00550F20 mov [esi], edx
    c.ecx = R32(0x921E04u);  // 00550F22 mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00550F28 add ecx, 0x744
    W32(c.esp + 0x20u, c.edi);  // 00550F2E mov [esp+0x20], edi
    W32(c.esp + 0x18u, 0xCE66BCD9u);  // 00550F32 mov dword ptr [esp+0x18], 0xCE66BCD9
    CallAt(c, 0x00464380, 0x00550F3F);  // 00550F3A call 0x00464380
    c.ecx = c.eax;  // 00550F3F mov ecx, eax
    CallAt(c, 0x004612F0, 0x00550F46);  // 00550F41 call 0x004612F0
    c.esi = c.eax;  // 00550F46 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00550F4B jnbe 0x00550F58
        Push(c, 0x4u);  // 00550F4D push 0x04
        Push(c, 0x1u);  // 00550F4F push 0x01
        c.ecx = c.esi;  // 00550F51 mov ecx, esi
        CallAt(c, 0x0045D480, 0x00550F58);  // 00550F53 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 00550F58 mov esi, [esi]
    c.edx = R32(0x8C8F04u);  // 00550F5A mov edx, [0x008C8F04]
    c.eax = c.esp + 0x18u;  // 00550F60 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00550F64 push eax
    c.ecx = c.esp + 0x14u;  // 00550F65 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00550F69 push ecx
    W32(c.esi, c.edx);  // 00550F6A mov [esi], edx
    c.ecx = R32(0x921E04u);  // 00550F6C mov ecx, [0x00921E04]
    c.ecx = c.ecx + 0x744u;  // 00550F72 add ecx, 0x744
    W32(c.esp + 0x20u, c.edi);  // 00550F78 mov [esp+0x20], edi
    W32(c.esp + 0x18u, 0x1C593687u);  // 00550F7C mov dword ptr [esp+0x18], 0x1C593687
    CallAt(c, 0x00464380, 0x00550F89);  // 00550F84 call 0x00464380
    c.ecx = c.eax;  // 00550F89 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00550F90);  // 00550F8B call 0x004612F0
    c.esi = c.eax;  // 00550F90 mov esi, eax
    if (R32(c.esi + 0x8u) > c.ebx) {  // 00550F95 jbe 0x00550FA9
        c.esi = R32(c.esi);  // 00550F97 mov esi, [esi]
        c.edx = R32(0x8C8EECu);  // 00550F99 mov edx, [0x008C8EEC]
        c.edi = Pop(c);  // 00550F9F pop edi
        W32(c.esi, c.edx);  // 00550FA0 mov [esi], edx
        c.esi = Pop(c);  // 00550FA2 pop esi
        c.ebp = Pop(c);  // 00550FA3 pop ebp
        c.ebx = Pop(c);  // 00550FA4 pop ebx
        c.esp = c.esp + 0x10u;  // 00550FA5 add esp, 0x10
        return Ret(c);  // 00550FA8 ret
    }
    Push(c, 0x4u);  // 00550FA9 push 0x04
    Push(c, 0x1u);  // 00550FAB push 0x01
    c.ecx = c.esi;  // 00550FAD mov ecx, esi
    CallAt(c, 0x0045D480, 0x00550FB4);  // 00550FAF call 0x0045D480
    c.esi = R32(c.esi);  // 00550FB4 mov esi, [esi]
    c.eax = R32(0x8C8EECu);  // 00550FB6 mov eax, [0x008C8EEC]
    c.edi = Pop(c);  // 00550FBB pop edi
    W32(c.esi, c.eax);  // 00550FBC mov [esi], eax
    c.esi = Pop(c);  // 00550FBE pop esi
    c.ebp = Pop(c);  // 00550FBF pop ebp
    c.ebx = Pop(c);  // 00550FC0 pop ebx
    c.esp = c.esp + 0x10u;  // 00550FC1 add esp, 0x10
    return Ret(c);  // 00550FC4 ret
}

// BroLvl_kasserine_HanomagDudePassengers (00553C10): the texts hanomag_dude, passenger1, passenger2, passenger3, passenger4, passenger5, passenger6, tag_passenger1, tag_passenger2, tag_passenger3, tag_passenger4, tag_passenger5, tag_passenger6; calls ScrString_AppendInt, ScriptString_Release, ScriptString_FromText, ScriptString_Copy, ScrField_Slot_B6ABDC5E, ScriptString_SetText, ScrField_hasweapon, BroScr_PutGunInHand; the script interface's 0x9221C4, 0x922520, 0x922928, 0x92216C, 0x922C44, 0x9224F4; a loop; an SEH frame
void BroLvl_kasserine_HanomagDudePassengers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00553C10 push 0xFFFFFFFF
    Push(c, 0x34B28Fu);  // 00553C12 push 0x34B28F
    c.eax = R32(c.fs_base);  // 00553C17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00553C1D push eax
    W32(c.fs_base, c.esp);  // 00553C1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00553C25 sub esp, 0x38
    Push(c, c.ebx);  // 00553C28 push ebx
    Push(c, c.ebp);  // 00553C29 push ebp
    c.ebp = 0u;  // 00553C2A xor ebp, ebp
    Push(c, c.esi);  // 00553C2C push esi
    Push(c, c.edi);  // 00553C2D push edi
    c.edi = 0u;  // 00553C2E xor edi, edi
    W32(c.esp + 0x30u, c.ebp);  // 00553C30 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 00553C34 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 00553C38 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 00553C3C mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 00553C40 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 00553C44 mov [esp+0x44], ebp
    c.esi = c.esi | 0xFFFFFFFFu;  // 00553C48 or esi, 0xFFFFFFFF
    goto loc_00553C50;  // 00553C4B jmp 0x00553C50
loc_00553C50:
    Push(c, c.edi);  // 00553C50 push edi
    c.eax = c.esp + 0x14u;  // 00553C51 lea eax, [esp+0x14]
    Push(c, 0x8043D8u);  // 00553C55 push 0x8043D8
    Push(c, c.eax);  // 00553C5A push eax
    CallAt(c, 0x0011A7D0, 0x00553C60);  // 00553C5B call 0x0011A7D0
    Push(c, c.ebp);  // 00553C60 push ebp
    Push(c, c.ebp);  // 00553C61 push ebp
    Push(c, c.ebp);  // 00553C62 push ebp
    Push(c, 0xD786B4Cu);  // 00553C63 push 0xD786B4C
    Push(c, c.eax);  // 00553C68 push eax
    W32(c.esp + 0x70u, c.ebp);  // 00553C69 mov [esp+0x70], ebp
    CallAt(c, R32(0x9221C4u), 0x00553C73);  // 00553C6D call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 00553C73 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00553C76 lea ecx, [esp+0x10]
    W32(c.esp + c.edi * 4 + 0x30u, c.eax);  // 00553C7A mov [esp+edi*4+0x30], eax
    W32(c.esp + 0x50u, c.esi);  // 00553C7E mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553C87);  // 00553C82 call 0x0011D640
    c.eax = R32(c.esp + c.edi * 4 + 0x30u);  // 00553C87 mov eax, [esp+edi*4+0x30]
    Push(c, c.ebp);  // 00553C8B push ebp
    Push(c, c.eax);  // 00553C8C push eax
    CallAt(c, R32(0x922520u), 0x00553C93);  // 00553C8D call [0x00922520]
    Push(c, 0xCu);  // 00553C93 push 0x0C
    W32(c.esp + c.edi * 4 + 0x3Cu, c.eax);  // 00553C95 mov [esp+edi*4+0x3C], eax
    c.ebx = c.eax;  // 00553C99 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x00553CA1);  // 00553C9B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00553CA1 add esp, 0x0C
    if (c.eax != c.ebp) {  // 00553CA6 jz 0x00553CBA
        W32(c.eax, 0x7F5BA0u);  // 00553CA8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531FB0u);  // 00553CAE mov dword ptr [eax+0x04], 0x531FB0
        W32(c.eax + 0x8u, c.ebx);  // 00553CB5 mov [eax+0x08], ebx
        goto loc_00553CBC;  // 00553CB8 jmp 0x00553CBC
    }
    c.eax = 0u;  // 00553CBA xor eax, eax
loc_00553CBC:
    Push(c, c.ebp);  // 00553CBC push ebp
    Push(c, c.eax);  // 00553CBD push eax
    Push(c, c.ebx);  // 00553CBE push ebx
    Push(c, c.ebp);  // 00553CBF push ebp
    Push(c, c.ebp);  // 00553CC0 push ebp
    Push(c, c.ebp);  // 00553CC1 push ebp
    CallAt(c, R32(0x92216Cu), 0x00553CC8);  // 00553CC2 call [0x0092216C]
    c.ebx = R32(c.esp + c.edi * 4 + 0x48u);  // 00553CC8 mov ebx, [esp+edi*4+0x48]
    Push(c, 0xCu);  // 00553CCC push 0x0C
    CallAt(c, R32(0x922928u), 0x00553CD4);  // 00553CCE call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00553CD4 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00553CD9 jz 0x00553CED
        W32(c.eax, 0x7F5BA0u);  // 00553CDB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 00553CE1 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebx);  // 00553CE8 mov [eax+0x08], ebx
        goto loc_00553CEF;  // 00553CEB jmp 0x00553CEF
    }
    c.eax = 0u;  // 00553CED xor eax, eax
loc_00553CEF:
    Push(c, c.ebp);  // 00553CEF push ebp
    Push(c, c.eax);  // 00553CF0 push eax
    Push(c, c.ebx);  // 00553CF1 push ebx
    Push(c, c.ebp);  // 00553CF2 push ebp
    Push(c, c.ebp);  // 00553CF3 push ebp
    Push(c, c.ebp);  // 00553CF4 push ebp
    CallAt(c, R32(0x92216Cu), 0x00553CFB);  // 00553CF5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00553CFB add esp, 0x18
    c.edi = c.edi + 1u;  // 00553CFE inc edi
    c.eax = 0u;  // 00553CFF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x6u)) ? 1u : 0u);  // 00553D04 setl al
    if (c.eax != c.ebp) goto loc_00553C50;  // 00553D09 jnz 0x00553C50
    Push(c, 0x7FC0B0u);  // 00553D0F push 0x7FC0B0
    c.ecx = c.esp + 0x14u;  // 00553D14 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553D1D);  // 00553D18 call 0x0011EB50
    Push(c, c.ecx);  // 00553D1D push ecx
    c.edx = c.esp + 0x14u;  // 00553D1E lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00553D22 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553D24 mov [esp+0x18], esp
    Push(c, c.edx);  // 00553D28 push edx
    W32(c.esp + 0x58u, 0x1u);  // 00553D29 mov dword ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D5E0, 0x00553D36);  // 00553D31 call 0x0011D5E0
    c.edi = R32(c.esp + 0x34u);  // 00553D36 mov edi, [esp+0x34]
    Push(c, c.edi);  // 00553D3A push edi
    CallAt(c, R32(0x922C44u), 0x00553D41);  // 00553D3B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553D41 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553D44 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553D48 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553D51);  // 00553D4C call 0x0011D640
    Push(c, 0x7FC0A4u);  // 00553D51 push 0x7FC0A4
    c.ecx = c.esp + 0x14u;  // 00553D56 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553D5F);  // 00553D5A call 0x0011EB50
    Push(c, c.ecx);  // 00553D5F push ecx
    c.eax = c.esp + 0x14u;  // 00553D60 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00553D64 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553D66 mov [esp+0x18], esp
    Push(c, c.eax);  // 00553D6A push eax
    W32(c.esp + 0x58u, 0x2u);  // 00553D6B mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011D5E0, 0x00553D78);  // 00553D73 call 0x0011D5E0
    c.ebx = R32(c.esp + 0x38u);  // 00553D78 mov ebx, [esp+0x38]
    Push(c, c.ebx);  // 00553D7C push ebx
    CallAt(c, R32(0x922C44u), 0x00553D83);  // 00553D7D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553D83 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553D86 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553D8A mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553D93);  // 00553D8E call 0x0011D640
    Push(c, 0x7FC088u);  // 00553D93 push 0x7FC088
    c.ecx = c.esp + 0x14u;  // 00553D98 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553DA1);  // 00553D9C call 0x0011EB50
    Push(c, c.ecx);  // 00553DA1 push ecx
    c.edx = c.esp + 0x14u;  // 00553DA2 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00553DA6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553DA8 mov [esp+0x18], esp
    Push(c, c.edx);  // 00553DAC push edx
    W32(c.esp + 0x58u, 0x3u);  // 00553DAD mov dword ptr [esp+0x58], 0x03
    CallAt(c, 0x0011D5E0, 0x00553DBA);  // 00553DB5 call 0x0011D5E0
    c.ebp = R32(c.esp + 0x3Cu);  // 00553DBA mov ebp, [esp+0x3C]
    Push(c, c.ebp);  // 00553DBE push ebp
    CallAt(c, R32(0x922C44u), 0x00553DC5);  // 00553DBF call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553DC5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553DC8 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553DCC mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553DD5);  // 00553DD0 call 0x0011D640
    Push(c, 0x7FC07Cu);  // 00553DD5 push 0x7FC07C
    c.ecx = c.esp + 0x14u;  // 00553DDA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553DE3);  // 00553DDE call 0x0011EB50
    Push(c, c.ecx);  // 00553DE3 push ecx
    c.eax = c.esp + 0x14u;  // 00553DE4 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00553DE8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553DEA mov [esp+0x18], esp
    Push(c, c.eax);  // 00553DEE push eax
    W32(c.esp + 0x58u, 0x4u);  // 00553DEF mov dword ptr [esp+0x58], 0x04
    CallAt(c, 0x0011D5E0, 0x00553DFC);  // 00553DF7 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x40u);  // 00553DFC mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 00553E00 push ecx
    CallAt(c, R32(0x922C44u), 0x00553E07);  // 00553E01 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553E07 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553E0A lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553E0E mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553E17);  // 00553E12 call 0x0011D640
    Push(c, 0x7FC070u);  // 00553E17 push 0x7FC070
    c.ecx = c.esp + 0x14u;  // 00553E1C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553E25);  // 00553E20 call 0x0011EB50
    Push(c, c.ecx);  // 00553E25 push ecx
    W32(c.esp + 0x54u, 0x5u);  // 00553E26 mov dword ptr [esp+0x54], 0x05
    c.ecx = c.esp;  // 00553E2E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553E30 mov [esp+0x18], esp
    c.edx = c.esp + 0x14u;  // 00553E34 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00553E38 push edx
    CallAt(c, 0x0011D5E0, 0x00553E3E);  // 00553E39 call 0x0011D5E0
    c.eax = R32(c.esp + 0x44u);  // 00553E3E mov eax, [esp+0x44]
    Push(c, c.eax);  // 00553E42 push eax
    CallAt(c, R32(0x922C44u), 0x00553E49);  // 00553E43 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553E49 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553E4C lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553E50 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553E59);  // 00553E54 call 0x0011D640
    Push(c, 0x8043CCu);  // 00553E59 push 0x8043CC
    c.ecx = c.esp + 0x14u;  // 00553E5E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00553E67);  // 00553E62 call 0x0011EB50
    Push(c, c.ecx);  // 00553E67 push ecx
    c.edx = c.esp + 0x14u;  // 00553E68 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00553E6C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00553E6E mov [esp+0x18], esp
    Push(c, c.edx);  // 00553E72 push edx
    W32(c.esp + 0x58u, 0x6u);  // 00553E73 mov dword ptr [esp+0x58], 0x06
    CallAt(c, 0x0011D5E0, 0x00553E80);  // 00553E7B call 0x0011D5E0
    c.eax = R32(c.esp + 0x48u);  // 00553E80 mov eax, [esp+0x48]
    Push(c, c.eax);  // 00553E84 push eax
    CallAt(c, R32(0x922C44u), 0x00553E8B);  // 00553E85 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00553E8B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00553E8E lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.esi);  // 00553E92 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00553E9B);  // 00553E96 call 0x0011D640
    Push(c, 0x7FC0BCu);  // 00553E9B push 0x7FC0BC
    Push(c, c.ecx);  // 00553EA0 push ecx
    c.eax = c.esp;  // 00553EA1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553EA3 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00553EA7 mov [eax], edi
    CallAt(c, 0x0012AD40, 0x00553EAE);  // 00553EA9 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553EAE add esp, 0x04
    c.ecx = c.eax;  // 00553EB1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553EB8);  // 00553EB3 call 0x0011DD20
    Push(c, 0x7F5C08u);  // 00553EB8 push 0x7F5C08
    Push(c, c.ecx);  // 00553EBD push ecx
    c.eax = c.esp;  // 00553EBE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553EC0 mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 00553EC4 mov [eax], ebx
    CallAt(c, 0x0012AD40, 0x00553ECB);  // 00553EC6 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553ECB add esp, 0x04
    c.ecx = c.eax;  // 00553ECE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553ED5);  // 00553ED0 call 0x0011DD20
    Push(c, 0x7FC094u);  // 00553ED5 push 0x7FC094
    Push(c, c.ecx);  // 00553EDA push ecx
    c.eax = c.esp;  // 00553EDB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553EDD mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 00553EE1 mov [eax], ebp
    CallAt(c, 0x0012AD40, 0x00553EE8);  // 00553EE3 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553EE8 add esp, 0x04
    c.ecx = c.eax;  // 00553EEB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553EF2);  // 00553EED call 0x0011DD20
    Push(c, 0x7F5BF8u);  // 00553EF2 push 0x7F5BF8
    Push(c, c.ecx);  // 00553EF7 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00553EF8 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00553EFC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553EFE mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00553F02 mov [eax], ecx
    CallAt(c, 0x0012AD40, 0x00553F09);  // 00553F04 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553F09 add esp, 0x04
    c.ecx = c.eax;  // 00553F0C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553F13);  // 00553F0E call 0x0011DD20
    c.edx = R32(c.esp + 0x40u);  // 00553F13 mov edx, [esp+0x40]
    Push(c, 0x7F5BE8u);  // 00553F17 push 0x7F5BE8
    Push(c, c.ecx);  // 00553F1C push ecx
    c.eax = c.esp;  // 00553F1D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553F1F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00553F23 mov [eax], edx
    CallAt(c, 0x0012AD40, 0x00553F2A);  // 00553F25 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553F2A add esp, 0x04
    c.ecx = c.eax;  // 00553F2D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553F34);  // 00553F2F call 0x0011DD20
    Push(c, 0x7F5BD8u);  // 00553F34 push 0x7F5BD8
    Push(c, c.ecx);  // 00553F39 push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00553F3A mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 00553F3E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553F40 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00553F44 mov [eax], ecx
    CallAt(c, 0x0012AD40, 0x00553F4B);  // 00553F46 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00553F4B add esp, 0x04
    c.ecx = c.eax;  // 00553F4E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00553F55);  // 00553F50 call 0x0011DD20
    c.ebx = R32(c.esp + 0x58u);  // 00553F55 mov ebx, [esp+0x58]
    c.esi = 0u;  // 00553F59 xor esi, esi
    c.ebp = 0x36B1A5u;  // 00553F5B mov ebp, 0x36B1A5
loc_00553F60:
    c.edx = R32(c.esp + c.esi * 4 + 0x30u);  // 00553F60 mov edx, [esp+esi*4+0x30]
    Push(c, c.ecx);  // 00553F64 push ecx
    c.eax = c.esp;  // 00553F65 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00553F67 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00553F6B mov [eax], edx
    CallAt(c, 0x001951F0, 0x00553F72);  // 00553F6D call 0x001951F0
    c.esp = c.esp + 0x4u;  // 00553F72 add esp, 0x04
    Push(c, c.ebp);  // 00553F75 push ebp
    Push(c, c.ecx);  // 00553F76 push ecx
    c.ecx = R32(c.esp + c.esi * 4 + 0x38u);  // 00553F77 mov ecx, [esp+esi*4+0x38]
    W32(c.eax, 0x0u);  // 00553F7B mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00553F81 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00553F83 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00553F87 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x00553F8E);  // 00553F89 call 0x001AD3F0
    c.xmm[0] = X86Xmm{};  // 00553F8E xorps xmm0, xmm0
    c.edx = R32(c.esp + c.esi * 4 + 0x38u);  // 00553F91 mov edx, [esp+esi*4+0x38]
    c.esp = c.esp + 0x4u;  // 00553F95 add esp, 0x04
    c.eax = c.esp;  // 00553F98 mov eax, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00553F9A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00553FA0 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00553FA6 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00553FAC movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00553FB2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00553FB8 movss [esp+0x30], xmm0
    W32(c.esp + 0x18u, c.esp);  // 00553FBE mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00553FC2 mov [eax], edx
    CallAt(c, 0x0012AD40, 0x00553FC9);  // 00553FC4 call 0x0012AD40
    Push(c, 0x0u);  // 00553FC9 push 0x00
    c.ecx = c.esp + 0x20u;  // 00553FCB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00553FCF push ecx
    c.edx = c.esp + 0x30u;  // 00553FD0 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00553FD4 push edx
    Push(c, c.eax);  // 00553FD5 push eax
    c.eax = R32(c.esp + c.esi * 4 + 0x44u);  // 00553FD6 mov eax, [esp+esi*4+0x44]
    Push(c, c.ebx);  // 00553FDA push ebx
    Push(c, c.eax);  // 00553FDB push eax
    CallAt(c, R32(0x9224F4u), 0x00553FE2);  // 00553FDC call [0x009224F4]
    c.edi = R32(c.esp + c.esi * 4 + 0x4Cu);  // 00553FE2 mov edi, [esp+esi*4+0x4C]
    Push(c, 0x14u);  // 00553FE6 push 0x14
    CallAt(c, R32(0x922928u), 0x00553FEE);  // 00553FE8 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00553FEE add esp, 0x20
    if (c.eax != 0) {  // 00553FF3 jz 0x0055400D
        W32(c.eax, 0x7F4C8Cu);  // 00553FF5 mov dword ptr [eax], 0x7F4C8C
        W32(c.eax + 0x4u, 0x550560u);  // 00553FFB mov dword ptr [eax+0x04], 0x550560
        W32(c.eax + 0x8u, c.edi);  // 00554002 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00554005 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebx);  // 00554008 mov [eax+0x10], ebx
        goto loc_0055400F;  // 0055400B jmp 0x0055400F
    }
    c.eax = 0u;  // 0055400D xor eax, eax
loc_0055400F:
    Push(c, 0x0u);  // 0055400F push 0x00
    Push(c, c.eax);  // 00554011 push eax
    Push(c, c.edi);  // 00554012 push edi
    Push(c, 0x0u);  // 00554013 push 0x00
    Push(c, 0x0u);  // 00554015 push 0x00
    Push(c, 0x0u);  // 00554017 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055401F);  // 00554019 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0055401F mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8C0u);  // 00554025 mov eax, [ecx+0x8C0]
    c.esp = c.esp + 0x18u;  // 0055402B add esp, 0x18
    if (c.eax != 0x2u) goto loc_0055406D;  // 00554031 jnz 0x0055406D
    c.edi = R32(c.esp + c.esi * 4 + 0x30u);  // 00554033 mov edi, [esp+esi*4+0x30]
    Push(c, 0xCu);  // 00554037 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055403F);  // 00554039 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0055403F add esp, 0x04
    if (c.eax != 0) {  // 00554044 jz 0x00554058
        W32(c.eax, 0x7F5BA0u);  // 00554046 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5324E0u);  // 0055404C mov dword ptr [eax+0x04], 0x5324E0
        W32(c.eax + 0x8u, c.edi);  // 00554053 mov [eax+0x08], edi
        goto loc_0055405A;  // 00554056 jmp 0x0055405A
    }
    c.eax = 0u;  // 00554058 xor eax, eax
loc_0055405A:
    Push(c, 0x0u);  // 0055405A push 0x00
    Push(c, c.eax);  // 0055405C push eax
    Push(c, c.edi);  // 0055405D push edi
    Push(c, 0x0u);  // 0055405E push 0x00
    Push(c, 0x0u);  // 00554060 push 0x00
    Push(c, 0x0u);  // 00554062 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0055406A);  // 00554064 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0055406A add esp, 0x18
loc_0055406D:
    c.esi = c.esi + 1u;  // 0055406D inc esi
    if (int32_t(c.esi) < int32_t(0x6u)) goto loc_00553F60;  // 00554071 jl 0x00553F60
    c.ecx = R32(c.esp + 0x48u);  // 00554077 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 0055407B pop edi
    c.esi = Pop(c);  // 0055407C pop esi
    c.ebp = Pop(c);  // 0055407D pop ebp
    W32(c.fs_base, c.ecx);  // 0055407E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00554085 pop ebx
    c.esp = c.esp + 0x44u;  // 00554086 add esp, 0x44
    return Ret(c);  // 00554089 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00532F00) { decomp::BroLvl_kasserine_ObjectiveByIndex(ctx); }
DECOMP_FUNC(00550B90) { decomp::BroLvl_kasserine_InitLevelHashTables(ctx); }
DECOMP_FUNC(00553C10) { decomp::BroLvl_kasserine_HanomagDudePassengers(ctx); }
