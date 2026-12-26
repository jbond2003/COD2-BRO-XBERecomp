// script/g_scr_runtime: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// AnimScript_StartEvent (00203280)
// AnimScript_StartEvent: the anim script event (eax; +8 the entity's handle, +0xc the anim, +0x14 the parameter
// definition) started. With no entity behind the handle the event is done (failed) at once. The entity's anim map
// (+0x230) must hold the name hash 0x98bcfc (0x83ce88), else nothing happens; when it also holds 0x98bd04
// (0x832b28) or 0x98bd00 (0x83ce54) the event is done and rebuilt (AnimScript_BuildEvent). Then a parameter set
// (0x8376b8) on the stack gets the anim as parameter 2 and is resolved; for each choice, its parameter 1 (an anim
// name) found in the map gives a waiter (0x20 bytes, 0x2028a0) for the entity named by its parameter 0 (import
// +0x84, field 0x98a4d4), appended to the list at 0x8feba8. The three name hashes are made once (bits of 0x98bd08).
// The frame is the game's own (0x6fc bytes, esi, edi, ebx, ebp saved), every call is made at the game's esp with its
// return address and the registers the game's code has there
void AnimScript_StartEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x6FCu;  // 00203280 sub esp, 0x6FC
    Push(c, c.esi);  // 00203286 push esi
    Push(c, c.edi);  // 00203287 push edi
    c.edi = c.eax;  // 00203288 mov edi, eax
    c.ecx = R32(c.edi + 0x8u);  // 0020328A mov ecx, [edi+0x08]
    c.eax = c.ecx;  // 0020328D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0020328F and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002032B6;  // 00203299 jnl 0x002032B6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0020329B mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002032A2 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002032B6;  // 002032A7 jnz 0x002032B6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002032A9 mov eax, [eax*8+0x97A968]
    c.esi = 0u;  // 002032B0 xor esi, esi
    if (c.eax != c.esi) goto loc_002032C4;  // 002032B4 jnz 0x002032C4
loc_002032B6:
    CallAt(c, 0x001FDDA0, 0x002032BB);  // 002032B6 call 0x001FDDA0
    c.edi = Pop(c);  // 002032BB pop edi
    c.esi = Pop(c);  // 002032BC pop esi
    c.esp = c.esp + 0x6FCu;  // 002032BD add esp, 0x6FC
    return Ret(c);  // 002032C3 ret
loc_002032C4:
    Push(c, c.ebx);  // 002032C4 push ebx
    c.ebx = R32(0x98BD08u);  // 002032C5 mov ebx, [0x0098BD08]
    ua = (c.ebx & 0xFF); ub = 0x1u;
    Push(c, c.ebp);  // 002032CE push ebp
    c.ebp = R32(c.eax + 0x230u);  // 002032CF mov ebp, [eax+0x230]
    W32(c.esp + 0x1Cu, c.ebp);  // 002032D5 mov [esp+0x1C], ebp
    if ((ua & ub) == 0) {  // 002032D9 jnz 0x002032F3
        c.ebx = c.ebx | 0x1u;  // 002032DB or ebx, 0x01
        c.edx = 0x832B28u;  // 002032DE mov edx, 0x832B28
        W32(0x98BD08u, c.ebx);  // 002032E3 mov [0x0098BD08], ebx
        CallAt(c, 0x00292FE0, 0x002032EE);  // 002032E9 call 0x00292FE0
        W32(0x98BD04u, c.eax);  // 002032EE mov [0x0098BD04], eax
    }
    if (((c.ebx & 0xFF) & 0x2u) == 0) {  // 002032F6 jnz 0x00203310
        c.ebx = c.ebx | 0x2u;  // 002032F8 or ebx, 0x02
        c.edx = 0x83CE54u;  // 002032FB mov edx, 0x83CE54
        W32(0x98BD08u, c.ebx);  // 00203300 mov [0x0098BD08], ebx
        CallAt(c, 0x00292FE0, 0x0020330B);  // 00203306 call 0x00292FE0
        W32(0x98BD00u, c.eax);  // 0020330B mov [0x0098BD00], eax
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 00203313 jnz 0x0020332D
        c.ebx = c.ebx | 0x4u;  // 00203315 or ebx, 0x04
        c.edx = 0x83CE88u;  // 00203318 mov edx, 0x83CE88
        W32(0x98BD08u, c.ebx);  // 0020331D mov [0x0098BD08], ebx
        CallAt(c, 0x00292FE0, 0x00203328);  // 00203323 call 0x00292FE0
        W32(0x98BCFCu, c.eax);  // 00203328 mov [0x0098BCFC], eax
    }
    if (c.ebp == c.esi) goto loc_0020353B;  // 0020332F jz 0x0020353B
    c.eax = R32(0x98BCFCu);  // 00203335 mov eax, [0x0098BCFC]
    c.ecx = c.esp + 0x10u;  // 0020333A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0020333E push ecx
    c.edx = c.ebp;  // 0020333F mov edx, ebp
    W32(c.esp + 0x14u, c.eax);  // 00203341 mov [esp+0x14], eax
    CallAt(c, 0x00013DF0, 0x0020334A);  // 00203345 call 0x00013DF0
    if ((c.eax & 0xFF) == 0) goto loc_0020353B;  // 0020334C jz 0x0020353B
    c.edx = R32(0x98BD04u);  // 00203352 mov edx, [0x0098BD04]
    c.eax = c.esp + 0x10u;  // 00203358 lea eax, [esp+0x10]
    W32(c.esp + 0x10u, c.edx);  // 0020335C mov [esp+0x10], edx
    Push(c, c.eax);  // 00203360 push eax
    c.edx = c.ebp;  // 00203361 mov edx, ebp
    CallAt(c, 0x00013DF0, 0x00203368);  // 00203363 call 0x00013DF0
    if ((c.eax & 0xFF) == 0) {  // 0020336A jnz 0x00203386
        c.ecx = R32(0x98BD00u);  // 0020336C mov ecx, [0x0098BD00]
        c.edx = c.esp + 0x10u;  // 00203372 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00203376 push edx
        c.edx = c.ebp;  // 00203377 mov edx, ebp
        W32(c.esp + 0x14u, c.ecx);  // 00203379 mov [esp+0x14], ecx
        CallAt(c, 0x00013DF0, 0x00203382);  // 0020337D call 0x00013DF0
        if ((c.eax & 0xFF) == 0) goto loc_00203391;  // 00203384 jz 0x00203391
    }
    CallAt(c, 0x001FDDA0, 0x0020338B);  // 00203386 call 0x001FDDA0
    Push(c, c.edi);  // 0020338B push edi
    CallAt(c, 0x00200450, 0x00203391);  // 0020338C call 0x00200450
loc_00203391:
    c.eax = R32(c.edi + 0x14u);  // 00203391 mov eax, [edi+0x14]
    W32(c.esp + 0x2B0u, c.eax);  // 00203394 mov [esp+0x2B0], eax
    c.eax = c.esp + 0x2B4u;  // 0020339B lea eax, [esp+0x2B4]
    W32(c.esp + 0xA0u, c.esi);  // 002033A2 mov [esp+0xA0], esi
    W32(c.esp + 0x1A4u, c.esi);  // 002033A9 mov [esp+0x1A4], esi
    W32(c.esp + 0x2A8u, c.esi);  // 002033B0 mov [esp+0x2A8], esi
    W32(c.esp + 0x2ACu, 0x8376B8u);  // 002033B7 mov dword ptr [esp+0x2AC], 0x8376B8
    CallAt(c, 0x00023690, 0x002033C7);  // 002033C2 call 0x00023690
    c.ecx = R32(c.edi + 0xCu);  // 002033C7 mov ecx, [edi+0x0C]
    Push(c, 0x7Fu);  // 002033CA push 0x7F
    Push(c, c.ecx);  // 002033CC push ecx
    c.edx = c.esp + 0x28u;  // 002033CD lea edx, [esp+0x28]
    Push(c, c.edx);  // 002033D1 push edx
    W8(c.esp + 0x510u, uint8_t(0x0u));  // 002033D2 mov byte ptr [esp+0x510], 0x00
    W32(c.esp + 0x714u, c.esi);  // 002033DA mov [esp+0x714], esi
    CallAt(c, 0x001EED80, 0x002033E6);  // 002033E1 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002033E6 add esp, 0x0C
    Push(c, 0x1u);  // 002033E9 push 0x01
    c.eax = c.esp + 0x24u;  // 002033EB lea eax, [esp+0x24]
    Push(c, c.eax);  // 002033EF push eax
    Push(c, 0x2u);  // 002033F0 push 0x02
    c.edx = c.esp + 0x2B8u;  // 002033F2 lea edx, [esp+0x2B8]
    W8(c.esp + 0xABu, uint8_t(0x0u));  // 002033F9 mov byte ptr [esp+0xAB], 0x00
    CallAt(c, 0x00024630, 0x00203406);  // 00203401 call 0x00024630
    c.edx = R32(c.esp + 0x2ACu);  // 00203406 mov edx, [esp+0x2AC]
    c.ecx = c.esp + 0xA0u;  // 0020340D lea ecx, [esp+0xA0]
    Push(c, c.ecx);  // 00203414 push ecx
    c.ecx = c.esp + 0x2B0u;  // 00203415 lea ecx, [esp+0x2B0]
    CallAt(c, R32(c.edx + 0x4u), 0x0020341F);  // 0020341C call [edx+0x04]
    ua = R32(c.esp + 0xA0u); ub = c.esi;
    W32(c.esp + 0x10u, c.esi);  // 00203426 mov [esp+0x10], esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_0020353B;  // 0020342A jle 0x0020353B
    c.eax = c.esp + 0x1A8u;  // 00203430 lea eax, [esp+0x1A8]
    W32(c.esp + 0x14u, c.eax);  // 00203437 mov [esp+0x14], eax
    goto loc_00203440;  // 0020343B jmp 0x00203440
loc_00203440:
    c.ecx = R32(c.esp + 0x14u);  // 00203440 mov ecx, [esp+0x14]
    c.edi = R32(c.ecx);  // 00203444 mov edi, [ecx]
    c.ebx = 0x1u;  // 00203446 mov ebx, 0x01
    CallAt(c, 0x00024940, 0x00203450);  // 0020344B call 0x00024940
    if (c.eax != 0) {  // 00203452 jz 0x00203458
        c.ebp = R32(c.eax);  // 00203454 mov ebp, [eax]
        goto loc_0020345A;  // 00203456 jmp 0x0020345A
    }
    c.ebp = 0u;  // 00203458 xor ebp, ebp
loc_0020345A:
    c.edx = c.ebp;  // 0020345A mov edx, ebp
    CallAt(c, 0x00292FE0, 0x00203461);  // 0020345C call 0x00292FE0
    c.esi = R32(c.esp + 0x1Cu);  // 00203461 mov esi, [esp+0x1C]
    c.edx = R32(c.esi + 0x10u);  // 00203465 mov edx, [esi+0x10]
    if (c.edx != 0) {  // 0020346A jz 0x00203470
        c.ecx = R32(c.edx);  // 0020346C mov ecx, [edx]
        goto loc_00203472;  // 0020346E jmp 0x00203472
    }
    c.ecx = 0u;  // 00203470 xor ecx, ecx
loc_00203472:
    c.esi = c.esi + 0x14u;  // 00203472 add esi, 0x14
    if (c.edx == c.esi) goto loc_00203518;  // 00203477 jz 0x00203518
    if (c.ecx == 0) goto loc_00203518;  // 0020347F jz 0x00203518
loc_00203485:
    if (R32(c.edx + 0x8u) != c.eax) {  // 00203488 jz 0x00203497
        c.edx = c.ecx;  // 0020348A mov edx, ecx
        c.ecx = R32(c.ecx);  // 0020348C mov ecx, [ecx]
        if (c.ecx != 0) goto loc_00203485;  // 00203490 jnz 0x00203485
        goto loc_00203518;  // 00203492 jmp 0x00203518
    }
    c.ebx = 0u;  // 00203497 xor ebx, ebx
    CallAt(c, 0x00024940, 0x0020349E);  // 00203499 call 0x00024940
    if (c.eax != 0) {  // 002034A0 jz 0x002034A6
        c.eax = R32(c.eax);  // 002034A2 mov eax, [eax]
        goto loc_002034A8;  // 002034A4 jmp 0x002034A8
    }
    c.eax = 0u;  // 002034A6 xor eax, eax
loc_002034A8:
    Push(c, c.eax);  // 002034A8 push eax
    c.ecx = c.esp + 0x1Cu;  // 002034A9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x002034B2);  // 002034AD call 0x0011EB50
    c.edx = R32(0x98A4D4u);  // 002034B2 mov edx, [0x0098A4D4]
    c.ecx = R32(0x95F49Cu);  // 002034B8 mov ecx, [0x0095F49C]
    Push(c, 0x0u);  // 002034BE push 0x00
    Push(c, 0x0u);  // 002034C0 push 0x00
    Push(c, 0x0u);  // 002034C2 push 0x00
    Push(c, c.edx);  // 002034C4 push edx
    c.eax = c.esp + 0x28u;  // 002034C5 lea eax, [esp+0x28]
    Push(c, c.eax);  // 002034C9 push eax
    CallAt(c, R32(c.ecx + 0x84u), 0x002034D0);  // 002034CA call [ecx+0x84]
    c.esp = c.esp + 0x14u;  // 002034D0 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 002034D3 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 002034D7 mov esi, eax
    CallAt(c, 0x0011D640, 0x002034DE);  // 002034D9 call 0x0011D640
    Push(c, 0x20u);  // 002034DE push 0x20
    CallAt(c, 0x00042C10, 0x002034E5);  // 002034E0 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002034E5 add esp, 0x04
    if (c.eax != 0) {  // 002034EA jz 0x002034F8
        Push(c, c.esi);  // 002034EC push esi
        c.ecx = c.ebp;  // 002034ED mov ecx, ebp
        c.edi = c.eax;  // 002034EF mov edi, eax
        CallAt(c, 0x002028A0, 0x002034F6);  // 002034F1 call 0x002028A0
        goto loc_002034FA;  // 002034F6 jmp 0x002034FA
    }
    c.eax = 0u;  // 002034F8 xor eax, eax
loc_002034FA:
    W32(c.eax, 0x8FEBA8u);  // 002034FA mov dword ptr [eax], 0x8FEBA8
    c.edx = R32(0x8FEBACu);  // 00203500 mov edx, [0x008FEBAC]
    W32(c.eax + 0x4u, c.edx);  // 00203506 mov [eax+0x04], edx
    c.ecx = c.edx;  // 00203509 mov ecx, edx
    W32(c.ecx, c.eax);  // 0020350B mov [ecx], eax
    W32(0x8FEBACu, c.eax);  // 0020350D mov [0x008FEBAC], eax
    W32(0x8FEBA0u, R32(0x8FEBA0u) + 1u);  // 00203512 inc [0x008FEBA0]
loc_00203518:
    c.eax = R32(c.esp + 0x10u);  // 00203518 mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 0020351C mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0xA0u);  // 00203520 mov ecx, [esp+0xA0]
    c.eax = c.eax + 1u;  // 00203527 inc eax
    c.edx = c.edx + 0x4u;  // 00203528 add edx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 0020352D mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.edx);  // 00203531 mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00203440;  // 00203535 jl 0x00203440
loc_0020353B:
    c.ebp = Pop(c);  // 0020353B pop ebp
    c.ebx = Pop(c);  // 0020353C pop ebx
    c.edi = Pop(c);  // 0020353D pop edi
    c.esi = Pop(c);  // 0020353E pop esi
    c.esp = c.esp + 0x6FCu;  // 0020353F add esp, 0x6FC
    return Ret(c);  // 00203545 ret
}

// Scr_QueueNotifyValue (002FBC40)
// queues a notify {next, prev, a1 at +0xc, a2 at +8, a value {kind, 0, 0, a3}} at the end of the list, no handler
// run; returns the new count (a failed allocation leaves a 0 as the game does)
void Scr_QueueNotifyValue(X86Context& c) {
    c.ecx = R32(0x95F56Cu);  // 002FBC40 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 002FBC46 push esi
    Push(c, 0x0u);  // 002FBC47 push 0x00
    Push(c, 0x14u);  // 002FBC49 push 0x14
    CallAt(c, 0x00044850, 0x002FBC50);  // 002FBC4B call 0x00044850
    c.esi = c.eax;  // 002FBC50 mov esi, eax
    if (c.esi == 0) goto loc_002FBCA8;  // 002FBC54 jz 0x002FBCA8
    c.ecx = R32(0x95F574u);  // 002FBC56 mov ecx, [0x0095F574]
    Push(c, 0x0u);  // 002FBC5C push 0x00
    Push(c, 0x10u);  // 002FBC5E push 0x10
    CallAt(c, 0x00044850, 0x002FBC65);  // 002FBC60 call 0x00044850
    if (c.eax != 0) {  // 002FBC67 jz 0x002FBC86
        c.ecx = R32(c.esp + 0x10u);  // 002FBC69 mov ecx, [esp+0x10]
        W32(c.eax + 0x4u, 0x0u);  // 002FBC6D mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, 0x0u);  // 002FBC74 mov dword ptr [eax+0x08], 0x00
        W32(c.eax, 0x8317ECu);  // 002FBC7B mov dword ptr [eax], 0x8317EC
        W32(c.eax + 0xCu, c.ecx);  // 002FBC81 mov [eax+0x0C], ecx
        goto loc_002FBC88;  // 002FBC84 jmp 0x002FBC88
    }
    c.eax = 0u;  // 002FBC86 xor eax, eax
loc_002FBC88:
    c.edx = R32(c.esp + 0xCu);  // 002FBC88 mov edx, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 002FBC8C mov ecx, [esp+0x08]
    W32(c.esi, 0x0u);  // 002FBC90 mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 002FBC96 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.edx);  // 002FBC9D mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.ecx);  // 002FBCA0 mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.eax);  // 002FBCA3 mov [esi+0x10], eax
    goto loc_002FBCAA;  // 002FBCA6 jmp 0x002FBCAA
loc_002FBCA8:
    c.esi = 0u;  // 002FBCA8 xor esi, esi
loc_002FBCAA:
    W32(c.esi, 0x8DD200u);  // 002FBCAA mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 002FBCB0 mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 002FBCB5 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 002FBCB8 mov [eax], esi
    c.eax = R32(0x8DD1F8u);  // 002FBCBA mov eax, [0x008DD1F8]
    c.eax = c.eax + 1u;  // 002FBCBF inc eax
    W32(0x8DD204u, c.esi);  // 002FBCC0 mov [0x008DD204], esi
    W32(0x8DD1F8u, c.eax);  // 002FBCC6 mov [0x008DD1F8], eax
    c.esi = Pop(c);  // 002FBCCB pop esi
    return Ret(c);  // 002FBCCC ret
}

// Scr_QueueNotifyValue_002FBD70 (002FBD70)
// queues a notify {next, prev, a1 at +0xc, a2 at +8, a value {kind, 0, 0, a3}} at the end of the list, no handler
// run; returns the new count (a failed allocation leaves a 0 as the game does)
void Scr_QueueNotifyValue_002FBD70(X86Context& c) {
    c.ecx = R32(0x95F56Cu);  // 002FBD70 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 002FBD76 push esi
    Push(c, 0x0u);  // 002FBD77 push 0x00
    Push(c, 0x14u);  // 002FBD79 push 0x14
    CallAt(c, 0x00044850, 0x002FBD80);  // 002FBD7B call 0x00044850
    c.esi = c.eax;  // 002FBD80 mov esi, eax
    if (c.esi == 0) goto loc_002FBDD8;  // 002FBD84 jz 0x002FBDD8
    c.ecx = R32(0x95F574u);  // 002FBD86 mov ecx, [0x0095F574]
    Push(c, 0x0u);  // 002FBD8C push 0x00
    Push(c, 0x10u);  // 002FBD8E push 0x10
    CallAt(c, 0x00044850, 0x002FBD95);  // 002FBD90 call 0x00044850
    if (c.eax != 0) {  // 002FBD97 jz 0x002FBDB6
        c.ecx = R32(c.esp + 0x10u);  // 002FBD99 mov ecx, [esp+0x10]
        W32(c.eax + 0x4u, 0x0u);  // 002FBD9D mov dword ptr [eax+0x04], 0x00
        W32(c.eax + 0x8u, 0x0u);  // 002FBDA4 mov dword ptr [eax+0x08], 0x00
        W32(c.eax, 0x8317D8u);  // 002FBDAB mov dword ptr [eax], 0x8317D8
        W32(c.eax + 0xCu, c.ecx);  // 002FBDB1 mov [eax+0x0C], ecx
        goto loc_002FBDB8;  // 002FBDB4 jmp 0x002FBDB8
    }
    c.eax = 0u;  // 002FBDB6 xor eax, eax
loc_002FBDB8:
    c.edx = R32(c.esp + 0xCu);  // 002FBDB8 mov edx, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 002FBDBC mov ecx, [esp+0x08]
    W32(c.esi, 0x0u);  // 002FBDC0 mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 002FBDC6 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.edx);  // 002FBDCD mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.ecx);  // 002FBDD0 mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.eax);  // 002FBDD3 mov [esi+0x10], eax
    goto loc_002FBDDA;  // 002FBDD6 jmp 0x002FBDDA
loc_002FBDD8:
    c.esi = 0u;  // 002FBDD8 xor esi, esi
loc_002FBDDA:
    W32(c.esi, 0x8DD200u);  // 002FBDDA mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 002FBDE0 mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 002FBDE5 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 002FBDE8 mov [eax], esi
    c.eax = R32(0x8DD1F8u);  // 002FBDEA mov eax, [0x008DD1F8]
    c.eax = c.eax + 1u;  // 002FBDEF inc eax
    W32(0x8DD204u, c.esi);  // 002FBDF0 mov [0x008DD204], esi
    W32(0x8DD1F8u, c.eax);  // 002FBDF6 mov [0x008DD1F8], eax
    c.esi = Pop(c);  // 002FBDFB pop esi
    return Ret(c);  // 002FBDFC ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00203280) { decomp::exact::AnimScript_StartEvent(ctx); }
DECOMP_FUNC(002FBC40) { decomp::exact::Scr_QueueNotifyValue(ctx); }
DECOMP_FUNC(002FBD70) { decomp::exact::Scr_QueueNotifyValue_002FBD70(ctx); }
