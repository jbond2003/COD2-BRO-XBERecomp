// qcommon / common, agent 3 round 18: small functions (0x2239C0, 0x223A20, 0x223A70, 0x224510, 0x224610, 0x224760,
// 0x248C60, 0x24EB50, 0x2595F0, 0x2935B0, 0x2935F0, 0x293960, 0x296780, 0x299790, 0x2A7D60, 0x2A97F0, 0x2A9810,
// 0x2A9830, 0x2A9840, 0x2B1D50).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r18(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r18(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r18(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 always set, sf and af clear)
inline uint32_t LahfOf_a3_r18(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r18(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// CL_LiveSessionEnd (002239C0): the session at 0x95F6FC reset as CL_ResetLiveSession, then the menus told
void CL_LiveSessionEnd(X86Context& c) {
    Push(c, c.esi);  // 002239C0 push esi
    c.esi = R32(0x95F6FCu);  // 002239C1 mov esi, [0x0095F6FC]
    c.eax = c.esi;  // 002239C7 mov eax, esi
    CallAt(c, 0x002233B0, 0x002239CE);  // 002239C9 call 0x002233B0
    c.eax = R32(c.esi + 0x14u);  // 002239CE mov eax, [esi+0x14]
    Push(c, c.eax);  // 002239D1 push eax
    CallAt(c, 0x000D35BD, 0x002239D7);  // 002239D2 call 0x000D35BD
    c.ecx = R32(c.esi + 0x14u);  // 002239D7 mov ecx, [esi+0x14]
    Push(c, c.ecx);  // 002239DA push ecx
    W32(c.esi + 0x4u, 0x0u);  // 002239DB mov dword ptr [esi+0x04], 0x00
    CallAt(c, 0x000D35BD, 0x002239E7);  // 002239E2 call 0x000D35BD
    c.eax = c.esi;  // 002239E7 mov eax, esi
    CallAt(c, 0x00222AA0, 0x002239EE);  // 002239E9 call 0x00222AA0
    c.edx = R32(c.esi);  // 002239EE mov edx, [esi]
    c.ecx = c.esi;  // 002239F0 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4Cu), 0x002239F5);  // 002239F2 call [edx+0x4C]
    W32(c.esi + 0xCu, 0x0u);  // 002239F5 mov dword ptr [esi+0x0C], 0x00
    c.eax = R32(0x95F8FCu);  // 002239FC mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00223A01 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x20u);  // 00223A04 mov eax, [ecx+0x20]
    c.ecx = R32(c.eax + 0x8u);  // 00223A07 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0x3Cu);  // 00223A0A mov eax, [eax+0x3C]
    c.edx = R32(c.ecx);  // 00223A0D mov edx, [ecx]
    Push(c, c.eax);  // 00223A0F push eax
    CallAt(c, R32(c.edx + 0xCu), 0x00223A13);  // 00223A10 call [edx+0x0C]
    SetLow8(c.eax, 0x1u);  // 00223A13 mov al, 0x01
    c.esi = Pop(c);  // 00223A15 pop esi
    return Ret(c);  // 00223A16 ret
}

// CL_LiveSessionAbort (00223A20): the session at 0x95F6FC marked aborted (+0x44CB) and reset
void CL_LiveSessionAbort(X86Context& c) {
    c.eax = R32(0x95F6FCu);  // 00223A20 mov eax, [0x0095F6FC]
    W8(c.eax + 0x44CBu, uint8_t(0x1u));  // 00223A25 mov byte ptr [eax+0x44CB], 0x01
    c.eax = R32(0x95F6FCu);  // 00223A2C mov eax, [0x0095F6FC]
    Push(c, c.esi);  // 00223A31 push esi
    c.esi = c.eax;  // 00223A32 mov esi, eax
    CallAt(c, 0x002233B0, 0x00223A39);  // 00223A34 call 0x002233B0
    c.ecx = R32(c.esi + 0x14u);  // 00223A39 mov ecx, [esi+0x14]
    Push(c, c.ecx);  // 00223A3C push ecx
    CallAt(c, 0x000D35BD, 0x00223A42);  // 00223A3D call 0x000D35BD
    c.edx = R32(c.esi + 0x14u);  // 00223A42 mov edx, [esi+0x14]
    Push(c, c.edx);  // 00223A45 push edx
    W32(c.esi + 0x4u, 0x0u);  // 00223A46 mov dword ptr [esi+0x04], 0x00
    CallAt(c, 0x000D35BD, 0x00223A52);  // 00223A4D call 0x000D35BD
    c.eax = c.esi;  // 00223A52 mov eax, esi
    CallAt(c, 0x00222AA0, 0x00223A59);  // 00223A54 call 0x00222AA0
    c.eax = R32(c.esi);  // 00223A59 mov eax, [esi]
    c.ecx = c.esi;  // 00223A5B mov ecx, esi
    CallAt(c, R32(c.eax + 0x4Cu), 0x00223A60);  // 00223A5D call [eax+0x4C]
    W32(c.esi + 0xCu, 0x0u);  // 00223A60 mov dword ptr [esi+0x0C], 0x00
    SetLow8(c.eax, 0x1u);  // 00223A67 mov al, 0x01
    c.esi = Pop(c);  // 00223A69 pop esi
    return Ret(c);  // 00223A6A ret
}

// CL_LiveSessionLeave (00223A70): the session at 0x95F6FC reset and the front end (0x31F6E0) told
void CL_LiveSessionLeave(X86Context& c) {
    Push(c, c.esi);  // 00223A70 push esi
    c.esi = R32(0x95F6FCu);  // 00223A71 mov esi, [0x0095F6FC]
    c.eax = c.esi;  // 00223A77 mov eax, esi
    CallAt(c, 0x002233B0, 0x00223A7E);  // 00223A79 call 0x002233B0
    c.eax = R32(c.esi + 0x14u);  // 00223A7E mov eax, [esi+0x14]
    Push(c, c.eax);  // 00223A81 push eax
    CallAt(c, 0x000D35BD, 0x00223A87);  // 00223A82 call 0x000D35BD
    c.ecx = R32(c.esi + 0x14u);  // 00223A87 mov ecx, [esi+0x14]
    Push(c, c.ecx);  // 00223A8A push ecx
    W32(c.esi + 0x4u, 0x0u);  // 00223A8B mov dword ptr [esi+0x04], 0x00
    CallAt(c, 0x000D35BD, 0x00223A97);  // 00223A92 call 0x000D35BD
    c.eax = c.esi;  // 00223A97 mov eax, esi
    CallAt(c, 0x00222AA0, 0x00223A9E);  // 00223A99 call 0x00222AA0
    c.edx = R32(c.esi);  // 00223A9E mov edx, [esi]
    c.ecx = c.esi;  // 00223AA0 mov ecx, esi
    CallAt(c, R32(c.edx + 0x4Cu), 0x00223AA5);  // 00223AA2 call [edx+0x4C]
    W32(c.esi + 0xCu, 0x0u);  // 00223AA5 mov dword ptr [esi+0x0C], 0x00
    c.eax = R32(0x95F900u);  // 00223AAC mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x00223AB6);  // 00223AB1 call 0x0031F6E0
    c.eax = R32(0x95F8F8u);  // 00223AB6 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00223ABB mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x50u);  // 00223ABE mov eax, [ecx+0x50]
    c.ecx = R32(c.eax + 0x8u);  // 00223AC1 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0x3Cu);  // 00223AC4 mov eax, [eax+0x3C]
    c.edx = R32(c.ecx);  // 00223AC7 mov edx, [ecx]
    Push(c, c.eax);  // 00223AC9 push eax
    CallAt(c, R32(c.edx + 0xCu), 0x00223ACD);  // 00223ACA call [edx+0x0C]
    SetLow8(c.eax, 0u);  // 00223ACD xor al, al
    c.esi = Pop(c);  // 00223ACF pop esi
    return Ret(c);  // 00223AD0 ret
}

// UI_LiveMenuUpdate2 (00224510): (ecx the menu; the time) a second live menu's frame
void UI_LiveMenuUpdate2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00224510 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 00224514 push ebx
    Push(c, c.esi);  // 00224515 push esi
    Push(c, c.edi);  // 00224516 push edi
    Push(c, c.eax);  // 00224517 push eax
    c.esi = c.ecx;  // 00224518 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0022451F);  // 0022451A call 0x00314BA0
    CallAt(c, 0x00331FB0, 0x00224524);  // 0022451F call 0x00331FB0
    c.eax = R32(c.esi + 0x34u);  // 00224524 mov eax, [esi+0x34]
    Push(c, 0x83CA6Cu);  // 00224527 push 0x83CA6C
    CallAt(c, 0x00321650, 0x00224531);  // 0022452C call 0x00321650
    c.ebx = c.eax;  // 00224531 mov ebx, eax
    c.eax = R32(c.esi + 0x34u);  // 00224533 mov eax, [esi+0x34]
    Push(c, 0x83CA7Cu);  // 00224536 push 0x83CA7C
    CallAt(c, 0x00321650, 0x00224540);  // 0022453B call 0x00321650
    c.ecx = c.esi + 0x44u;  // 00224540 lea ecx, [esi+0x44]
    Push(c, c.ecx);  // 00224543 push ecx
    c.edi = c.eax;  // 00224544 mov edi, eax
    CallAt(c, 0x002228E0, 0x0022454B);  // 00224546 call 0x002228E0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x49u)));  // 0022454B mov al, byte ptr [esi+0x49]
    c.ebx = 0u;  // 0022454E xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00224550 add esp, 0x04
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_00224566;  // 00224555 jz 0x00224566
    c.edx = R32(0x95F6FCu);  // 00224557 mov edx, [0x0095F6FC]
    if (R32(c.edx + 0x4u) == 0x1u) goto loc_00224566;  // 00224561 jz 0x00224566
    W8(c.esi + 0x49u, uint8_t((c.ebx & 0xFF)));  // 00224563 mov byte ptr [esi+0x49], bl
loc_00224566:
    c.ecx = R32(0x95F6FCu);  // 00224566 mov ecx, [0x0095F6FC]
    c.eax = R32(c.ecx + 0x10u);  // 0022456C mov eax, [ecx+0x10]
    if (c.eax == 0x2u) {  // 00224572 jnz 0x0022457E
        W32(c.ecx + 0x10u, c.ebx);  // 00224574 mov [ecx+0x10], ebx
        CallAt(c, 0x00224160, 0x0022457C);  // 00224577 call 0x00224160
        goto loc_0022458B;  // 0022457C jmp 0x0022458B
    }
    if (c.eax != 0x3u) goto loc_0022458B;  // 00224581 jnz 0x0022458B
    W32(c.ecx + 0x10u, c.ebx);  // 00224583 mov [ecx+0x10], ebx
    CallAt(c, 0x00224060, 0x0022458B);  // 00224586 call 0x00224060
loc_0022458B:
    c.edx = R32(0x95F6FCu);  // 0022458B mov edx, [0x0095F6FC]
    c.edi = R32(c.edx + 0x4u);  // 00224591 mov edi, [edx+0x04]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x48u)));  // 00224594 mov al, byte ptr [esi+0x48]
    c.ecx = 0u;  // 00224597 xor ecx, ecx
    SetLow8(c.ecx, (c.edi == 0x2u) ? 1u : 0u);  // 0022459C setz cl
    c.edx = (c.eax & 0xFF);  // 0022459F movzx edx, al
    if (c.edx == c.ecx) goto loc_002245FB;  // 002245A4 jz 0x002245FB
    c.ecx = R32(c.esi + 0x4u);  // 002245A6 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx);  // 002245A9 mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 002245AB mov edx, [ecx]
    Push(c, c.eax);  // 002245AD push eax
    CallAt(c, R32(c.edx + 0x20u), 0x002245B1);  // 002245AE call [edx+0x20]
    c.eax = R32(c.esi + 0x4u);  // 002245B1 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 002245B4 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 002245B7 mov edx, [ecx]
    c.eax = 0u;  // 002245B9 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x48u)));  // 002245BB mov al, byte ptr [esi+0x48]
    Push(c, c.eax);  // 002245BE push eax
    CallAt(c, R32(c.edx + 0x20u), 0x002245C2);  // 002245BF call [edx+0x20]
    c.ecx = R32(c.esi + 0x4u);  // 002245C2 mov ecx, [esi+0x04]
    ua = uint32_t(R8(c.esi + 0x48u)); ub = (c.ebx & 0xFF);
    c.ecx = R32(c.ecx + 0x8u);  // 002245C8 mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx);  // 002245CB mov edx, [ecx]
    if (ua != ub) {  // 002245CD jz 0x002245DD
        Push(c, 0x83CA4Cu);  // 002245CF push 0x83CA4C
        CallAt(c, R32(c.edx + 0x30u), 0x002245D7);  // 002245D4 call [edx+0x30]
        Push(c, 0x1u);  // 002245D7 push 0x01
        Push(c, 0x2u);  // 002245D9 push 0x02
        goto loc_002245E8;  // 002245DB jmp 0x002245E8
    }
    Push(c, 0x83CA5Cu);  // 002245DD push 0x83CA5C
    CallAt(c, R32(c.edx + 0x30u), 0x002245E5);  // 002245E2 call [edx+0x30]
    Push(c, 0x1u);  // 002245E5 push 0x01
    Push(c, c.ebx);  // 002245E7 push ebx
loc_002245E8:
    c.eax = R32(c.esi);  // 002245E8 mov eax, [esi]
    c.ecx = c.esi;  // 002245EA mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x002245F2);  // 002245EC call [eax+0x88]
    SetLow8(c.ecx, (uint32_t(R8(c.esi + 0x48u)) == (c.ebx & 0xFF)) ? 1u : 0u);  // 002245F5 setz cl
    W8(c.esi + 0x48u, uint8_t((c.ecx & 0xFF)));  // 002245F8 mov byte ptr [esi+0x48], cl
loc_002245FB:
    c.edi = Pop(c);  // 002245FB pop edi
    c.esi = Pop(c);  // 002245FC pop esi
    c.ebx = Pop(c);  // 002245FD pop ebx
    return Ret(c, 0x4);  // 002245FE ret 0x04
}

// UI_LiveMenuOpen (00224610): (ecx the menu; the mode) the live menu opened and its items reset
void UI_LiveMenuOpen(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00224610 push esi
    Push(c, c.edi);  // 00224611 push edi
    c.edi = R32(0x95F6FCu);  // 00224612 mov edi, [0x0095F6FC]
    c.esi = c.ecx;  // 00224618 mov esi, ecx
    c.eax = R32(c.esi + 0x34u);  // 0022461A mov eax, [esi+0x34]
    Push(c, 0x83CA7Cu);  // 0022461D push 0x83CA7C
    W32(c.esi + 0x44u, 0x0u);  // 00224622 mov dword ptr [esi+0x44], 0x00
    CallAt(c, 0x00321650, 0x0022462E);  // 00224629 call 0x00321650
    c.edx = R32(c.eax);  // 0022462E mov edx, [eax]
    Push(c, 0x0u);  // 00224630 push 0x00
    c.ecx = c.eax;  // 00224632 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00224637);  // 00224634 call [edx+0x7C]
    c.eax = R32(c.esi + 0x34u);  // 00224637 mov eax, [esi+0x34]
    Push(c, 0x83CA6Cu);  // 0022463A push 0x83CA6C
    CallAt(c, 0x00321650, 0x00224644);  // 0022463F call 0x00321650
    c.edx = R32(c.eax);  // 00224644 mov edx, [eax]
    Push(c, 0x0u);  // 00224646 push 0x00
    c.ecx = c.eax;  // 00224648 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0022464D);  // 0022464A call [edx+0x7C]
    c.eax = R32(c.esp + 0xCu);  // 0022464D mov eax, [esp+0x0C]
    W32(c.esi + 0x3Cu, c.eax);  // 00224651 mov [esi+0x3C], eax
    SetLow8(c.ecx, (R32(c.edi + 0x4u) == 0x2u) ? 1u : 0u);  // 00224658 setz cl
    W8(c.esi + 0x48u, uint8_t((c.ecx & 0xFF)));  // 0022465B mov byte ptr [esi+0x48], cl
    c.ecx = c.esi;  // 0022465E mov ecx, esi
    CallAt(c, 0x00314B20, 0x00224665);  // 00224660 call 0x00314B20
    if (R32(c.edi + 0x4u) == 0x2u) {  // 00224669 jnz 0x0022469A
        c.edx = R32(c.esi + 0x4u);  // 0022466B mov edx, [esi+0x04]
        c.ecx = R32(c.edx);  // 0022466E mov ecx, [edx]
        c.eax = R32(c.ecx);  // 00224670 mov eax, [ecx]
        Push(c, 0x0u);  // 00224672 push 0x00
        CallAt(c, R32(c.eax + 0x20u), 0x00224677);  // 00224674 call [eax+0x20]
        c.ecx = R32(c.esi + 0x4u);  // 00224677 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + 0x4u);  // 0022467A mov ecx, [ecx+0x04]
        c.edx = R32(c.ecx);  // 0022467D mov edx, [ecx]
        Push(c, 0x0u);  // 0022467F push 0x00
        CallAt(c, R32(c.edx + 0x20u), 0x00224684);  // 00224681 call [edx+0x20]
        c.eax = R32(c.esi + 0x4u);  // 00224684 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x8u);  // 00224687 mov ecx, [eax+0x08]
        c.edx = R32(c.ecx);  // 0022468A mov edx, [ecx]
        Push(c, 0x83CA5Cu);  // 0022468C push 0x83CA5C
        CallAt(c, R32(c.edx + 0x30u), 0x00224694);  // 00224691 call [edx+0x30]
        Push(c, 0x1u);  // 00224694 push 0x01
        Push(c, 0x0u);  // 00224696 push 0x00
        goto loc_002246C7;  // 00224698 jmp 0x002246C7
    }
    c.ecx = R32(c.esi + 0x4u);  // 0022469A mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx);  // 0022469D mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 0022469F mov edx, [ecx]
    Push(c, 0x1u);  // 002246A1 push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x002246A6);  // 002246A3 call [edx+0x20]
    c.eax = R32(c.esi + 0x4u);  // 002246A6 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 002246A9 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 002246AC mov edx, [ecx]
    Push(c, 0x1u);  // 002246AE push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x002246B3);  // 002246B0 call [edx+0x20]
    c.eax = R32(c.esi + 0x4u);  // 002246B3 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 002246B6 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 002246B9 mov edx, [ecx]
    Push(c, 0x83CA4Cu);  // 002246BB push 0x83CA4C
    CallAt(c, R32(c.edx + 0x30u), 0x002246C3);  // 002246C0 call [edx+0x30]
    Push(c, 0x1u);  // 002246C3 push 0x01
    Push(c, 0x2u);  // 002246C5 push 0x02
loc_002246C7:
    c.eax = R32(c.esi);  // 002246C7 mov eax, [esi]
    c.ecx = c.esi;  // 002246C9 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x002246D1);  // 002246CB call [eax+0x88]
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 002246D1 mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) != 0) goto loc_0022470F;  // 002246D8 jnz 0x0022470F
    Push(c, 0x82CACCu);  // 002246DA push 0x82CACC
    CallAt(c, 0x00332030, 0x002246E4);  // 002246DF call 0x00332030
    c.esp = c.esp + 0x4u;  // 002246E4 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0022470F;  // 002246E9 jz 0x0022470F
    c.ecx = R32(0x95F458u);  // 002246EB mov ecx, [0x0095F458]
    Push(c, 0x43F00000u);  // 002246F1 push 0x43F00000
    Push(c, 0x44200000u);  // 002246F6 push 0x44200000
    Push(c, 0x0u);  // 002246FB push 0x00
    Push(c, 0x0u);  // 002246FD push 0x00
    Push(c, c.ecx);  // 002246FF push ecx
    CallAt(c, 0x0005DED0, 0x00224705);  // 00224700 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 00224705 add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 00224708 mov byte ptr [0x0095F91A], 0x01
loc_0022470F:
    ua = R32(c.edi + 0x4470u); ub = 0x1u;
    c.eax = R32(c.edi + 0x44D0u);  // 00224716 mov eax, [edi+0x44D0]
    if (ua == ub) {  // 0022471C jnz 0x00224720
        c.eax = 0u;  // 0022471E xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 00224720 imul eax, eax, 0xFE8
    ua = uint32_t(R8(c.eax + c.edi * 1 + 0x6Cu)); ub = 0x1u;
    c.edi = Pop(c);  // 0022472B pop edi
    if ((ua & ub) != 0) {  // 0022472C jz 0x00224742
        c.edx = R32(c.esi + 0x4u);  // 0022472E mov edx, [esi+0x04]
        c.ecx = R32(c.edx + 0x4u);  // 00224731 mov ecx, [edx+0x04]
        c.eax = R32(c.ecx);  // 00224734 mov eax, [ecx]
        c.esi = Pop(c);  // 00224736 pop esi
        W32(c.esp + 0x4u, 0x83CA34u);  // 00224737 mov dword ptr [esp+0x04], 0x83CA34
        return Jump(c, R32(c.eax + 0x30u));  // 0022473F jmp [eax+0x30]
    }
    c.ecx = R32(c.esi + 0x4u);  // 00224742 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 00224745 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 00224748 mov edx, [ecx]
    c.esi = Pop(c);  // 0022474A pop esi
    W32(c.esp + 0x4u, 0x83CA1Cu);  // 0022474B mov dword ptr [esp+0x04], 0x83CA1C
    return Jump(c, R32(c.edx + 0x30u));  // 00224753 jmp [edx+0x30]
}

// UI_LiveMenuOpen2 (00224760): (ecx the menu; the mode) a second live menu opened
void UI_LiveMenuOpen2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00224760 push esi
    Push(c, c.edi);  // 00224761 push edi
    c.edi = R32(0x95F6FCu);  // 00224762 mov edi, [0x0095F6FC]
    c.esi = c.ecx;  // 00224768 mov esi, ecx
    c.eax = R32(c.esi + 0x34u);  // 0022476A mov eax, [esi+0x34]
    Push(c, 0x83CA7Cu);  // 0022476D push 0x83CA7C
    W32(c.esi + 0x44u, 0x0u);  // 00224772 mov dword ptr [esi+0x44], 0x00
    CallAt(c, 0x00321650, 0x0022477E);  // 00224779 call 0x00321650
    c.edx = R32(c.eax);  // 0022477E mov edx, [eax]
    Push(c, 0x0u);  // 00224780 push 0x00
    c.ecx = c.eax;  // 00224782 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00224787);  // 00224784 call [edx+0x7C]
    c.eax = R32(c.esi + 0x34u);  // 00224787 mov eax, [esi+0x34]
    Push(c, 0x83CA6Cu);  // 0022478A push 0x83CA6C
    CallAt(c, 0x00321650, 0x00224794);  // 0022478F call 0x00321650
    c.edx = R32(c.eax);  // 00224794 mov edx, [eax]
    Push(c, 0x0u);  // 00224796 push 0x00
    c.ecx = c.eax;  // 00224798 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0022479D);  // 0022479A call [edx+0x7C]
    c.eax = R32(c.esp + 0xCu);  // 0022479D mov eax, [esp+0x0C]
    if (c.eax != 0xFFFFFFFFu) {  // 002247A4 jz 0x002247A9
        W32(c.esi + 0x3Cu, c.eax);  // 002247A6 mov [esi+0x3C], eax
    }
    SetLow8(c.eax, (R32(c.edi + 0x4u) == 0x2u) ? 1u : 0u);  // 002247AD setz al
    c.ecx = c.esi;  // 002247B0 mov ecx, esi
    W8(c.esi + 0x48u, uint8_t((c.eax & 0xFF)));  // 002247B2 mov byte ptr [esi+0x48], al
    CallAt(c, 0x00314B20, 0x002247BA);  // 002247B5 call 0x00314B20
    c.ecx = R32(c.esi + 0x4u);  // 002247BA mov ecx, [esi+0x04]
    ua = R32(c.edi + 0x4u); ub = 0x2u;
    c.ecx = R32(c.ecx);  // 002247C1 mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 002247C3 mov edx, [ecx]
    if (ua == ub) {  // 002247C5 jnz 0x002247EF
        Push(c, 0x0u);  // 002247C7 push 0x00
        CallAt(c, R32(c.edx + 0x20u), 0x002247CC);  // 002247C9 call [edx+0x20]
        c.eax = R32(c.esi + 0x4u);  // 002247CC mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x4u);  // 002247CF mov ecx, [eax+0x04]
        c.edx = R32(c.ecx);  // 002247D2 mov edx, [ecx]
        Push(c, 0x0u);  // 002247D4 push 0x00
        CallAt(c, R32(c.edx + 0x20u), 0x002247D9);  // 002247D6 call [edx+0x20]
        c.eax = R32(c.esi + 0x4u);  // 002247D9 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x8u);  // 002247DC mov ecx, [eax+0x08]
        c.edx = R32(c.ecx);  // 002247DF mov edx, [ecx]
        Push(c, 0x83CA5Cu);  // 002247E1 push 0x83CA5C
        CallAt(c, R32(c.edx + 0x30u), 0x002247E9);  // 002247E6 call [edx+0x30]
        Push(c, 0x1u);  // 002247E9 push 0x01
        Push(c, 0x0u);  // 002247EB push 0x00
        goto loc_00224815;  // 002247ED jmp 0x00224815
    }
    Push(c, 0x1u);  // 002247EF push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x002247F4);  // 002247F1 call [edx+0x20]
    c.eax = R32(c.esi + 0x4u);  // 002247F4 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 002247F7 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 002247FA mov edx, [ecx]
    Push(c, 0x1u);  // 002247FC push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x00224801);  // 002247FE call [edx+0x20]
    c.eax = R32(c.esi + 0x4u);  // 00224801 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00224804 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 00224807 mov edx, [ecx]
    Push(c, 0x83CA4Cu);  // 00224809 push 0x83CA4C
    CallAt(c, R32(c.edx + 0x30u), 0x00224811);  // 0022480E call [edx+0x30]
    Push(c, 0x1u);  // 00224811 push 0x01
    Push(c, 0x2u);  // 00224813 push 0x02
loc_00224815:
    c.eax = R32(c.esi);  // 00224815 mov eax, [esi]
    c.ecx = c.esi;  // 00224817 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0022481F);  // 00224819 call [eax+0x88]
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 0022481F mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) != 0) goto loc_0022485D;  // 00224826 jnz 0x0022485D
    Push(c, 0x82CACCu);  // 00224828 push 0x82CACC
    CallAt(c, 0x00332030, 0x00224832);  // 0022482D call 0x00332030
    c.esp = c.esp + 0x4u;  // 00224832 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0022485D;  // 00224837 jz 0x0022485D
    c.ecx = R32(0x95F458u);  // 00224839 mov ecx, [0x0095F458]
    Push(c, 0x43F00000u);  // 0022483F push 0x43F00000
    Push(c, 0x44200000u);  // 00224844 push 0x44200000
    Push(c, 0x0u);  // 00224849 push 0x00
    Push(c, 0x0u);  // 0022484B push 0x00
    Push(c, c.ecx);  // 0022484D push ecx
    CallAt(c, 0x0005DED0, 0x00224853);  // 0022484E call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 00224853 add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 00224856 mov byte ptr [0x0095F91A], 0x01
loc_0022485D:
    ua = R32(c.edi + 0x4470u); ub = 0x1u;
    c.eax = R32(c.edi + 0x44D0u);  // 00224864 mov eax, [edi+0x44D0]
    if (ua == ub) {  // 0022486A jnz 0x0022486E
        c.eax = 0u;  // 0022486C xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 0022486E imul eax, eax, 0xFE8
    ua = uint32_t(R8(c.eax + c.edi * 1 + 0x6Cu)); ub = 0x1u;
    c.edi = Pop(c);  // 00224879 pop edi
    if ((ua & ub) != 0) {  // 0022487A jz 0x00224890
        c.edx = R32(c.esi + 0x4u);  // 0022487C mov edx, [esi+0x04]
        c.ecx = R32(c.edx + 0x4u);  // 0022487F mov ecx, [edx+0x04]
        c.eax = R32(c.ecx);  // 00224882 mov eax, [ecx]
        c.esi = Pop(c);  // 00224884 pop esi
        W32(c.esp + 0x4u, 0x83CA34u);  // 00224885 mov dword ptr [esp+0x04], 0x83CA34
        return Jump(c, R32(c.eax + 0x30u));  // 0022488D jmp [eax+0x30]
    }
    c.ecx = R32(c.esi + 0x4u);  // 00224890 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 00224893 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 00224896 mov edx, [ecx]
    c.esi = Pop(c);  // 00224898 pop esi
    W32(c.esp + 0x4u, 0x83CA1Cu);  // 00224899 mov dword ptr [esp+0x04], 0x83CA1C
    return Jump(c, R32(c.edx + 0x30u));  // 002248A1 jmp [edx+0x30]
}

// Com_ForEachHandle (00248C60): (edi the function) called on each handle of the tables at 0x8DDAE0 and 0x8DDB70
void Com_ForEachHandle(X86Context& c) {
    Push(c, c.esi);  // 00248C60 push esi
    c.esi = 0u;  // 00248C61 xor esi, esi
loc_00248C63:
    c.eax = R32(c.esi + 0x8DDAE0u);  // 00248C63 mov eax, [esi+0x8DDAE0]
    Push(c, c.eax);  // 00248C69 push eax
    CallAt(c, c.edi, 0x00248C6C);  // 00248C6A call edi
    c.esi = c.esi + 0x8u;  // 00248C6C add esi, 0x08
    c.esp = c.esp + 0x4u;  // 00248C6F add esp, 0x04
    if (c.esi < 0x90u) goto loc_00248C63;  // 00248C78 jb 0x00248C63
    c.esi = 0u;  // 00248C7A xor esi, esi
    c.esp = c.esp;  // 00248C7C lea esp, [esp]
loc_00248C80:
    c.ecx = R32(c.esi + 0x8DDB70u);  // 00248C80 mov ecx, [esi+0x8DDB70]
    Push(c, c.ecx);  // 00248C86 push ecx
    CallAt(c, c.edi, 0x00248C89);  // 00248C87 call edi
    c.esi = c.esi + 0x8u;  // 00248C89 add esi, 0x08
    c.esp = c.esp + 0x4u;  // 00248C8C add esp, 0x04
    if (c.esi < 0x80u) goto loc_00248C80;  // 00248C95 jb 0x00248C80
    c.esi = Pop(c);  // 00248C97 pop esi
    return Ret(c);  // 00248C98 ret
}

// G_ResetPlayerState (0024EB50): (edi the entity) the player's times reset and each client updated (0x2B5690)
void G_ResetPlayerState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x23Cu);  // 0024EB50 mov eax, [edi+0x23C]
    c.ecx = R32(0x950CECu);  // 0024EB56 mov ecx, [0x00950CEC]
    Push(c, c.ebx);  // 0024EB5C push ebx
    W32(c.eax + 0x108u, c.ecx);  // 0024EB5D mov [eax+0x108], ecx
    c.edx = R32(0x950CECu);  // 0024EB63 mov edx, [0x00950CEC]
    Push(c, c.ebp);  // 0024EB69 push ebp
    c.ebp = R32(0x95F4D4u);  // 0024EB6A mov ebp, [0x0095F4D4]
    c.ebx = 0x1u;  // 0024EB70 mov ebx, 0x01
    ua = c.ebp; ub = c.ebx;
    W32(c.edi + 0x350u, c.edx);  // 0024EB77 mov [edi+0x350], edx
    Push(c, c.esi);  // 0024EB7D push esi
    W32(0x986018u, c.ebx);  // 0024EB7E mov [0x00986018], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0024EBA2;  // 0024EB84 jl 0x0024EBA2
    goto loc_0024EB90;  // 0024EB86 jmp 0x0024EB90
loc_0024EB90:
    c.esi = R32(c.edi + 0x23Cu);  // 0024EB90 mov esi, [edi+0x23C]
    c.eax = c.ebx;  // 0024EB96 mov eax, ebx
    CallAt(c, 0x002B5690, 0x0024EB9D);  // 0024EB98 call 0x002B5690
    c.ebx = c.ebx + 1u;  // 0024EB9D inc ebx
    if (int32_t(c.ebx) <= int32_t(c.ebp)) goto loc_0024EB90;  // 0024EBA0 jle 0x0024EB90
loc_0024EBA2:
    c.esi = 0x1u;  // 0024EBA2 mov esi, 0x01
    ua = c.ebp; ub = c.esi;
    W32(0x986018u, 0x0u);  // 0024EBA9 mov dword ptr [0x00986018], 0x00
    if (int32_t(ua) < int32_t(ub)) goto loc_0024EBEC;  // 0024EBB3 jl 0x0024EBEC
loc_0024EBB5:
    c.edx = R32(c.edi + 0x23Cu);  // 0024EBB5 mov edx, [edi+0x23C]
    c.ecx = c.esi;  // 0024EBBB mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 0024EBBD and ecx, 0x1F
    c.eax = 0x1u;  // 0024EBC0 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0024EBC5 shl eax, cl
    c.ecx = c.esi;  // 0024EBC7 mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0024EBC9 sar ecx, 0x05
    if ((R32(c.edx + c.ecx * 4 + 0x3F0u) & c.eax) != 0) {  // 0024EBD3 jz 0x0024EBE7
        Push(c, 0x1u);  // 0024EBD5 push 0x01
        Push(c, 0x3E6u);  // 0024EBD7 push 0x3E6
        Push(c, c.esi);  // 0024EBDC push esi
        c.eax = c.edi;  // 0024EBDD mov eax, edi
        CallAt(c, 0x0024E7A0, 0x0024EBE4);  // 0024EBDF call 0x0024E7A0
        c.esp = c.esp + 0xCu;  // 0024EBE4 add esp, 0x0C
    }
    c.esi = c.esi + 1u;  // 0024EBE7 inc esi
    if (int32_t(c.esi) <= int32_t(c.ebp)) goto loc_0024EBB5;  // 0024EBEA jle 0x0024EBB5
loc_0024EBEC:
    c.esi = Pop(c);  // 0024EBEC pop esi
    c.ebp = Pop(c);  // 0024EBED pop ebp
    c.ebx = Pop(c);  // 0024EBEE pop ebx
    return Ret(c);  // 0024EBEF ret
}

// G_ComputeViewAngles (002595F0): (the entity, the mode) the view angles for a mode
void G_ComputeViewAngles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x48u;  // 002595F0 sub esp, 0x48
    c.eax = R32(c.esp + 0x4Cu);  // 002595F3 mov eax, [esp+0x4C]
    { uint32_t ea = (uint32_t)(0x83F110u); x87_push(c, kernel::G<double>(ea)); }  // 002595F7 fld [0x0083F110]
    Push(c, c.ebx);  // 002595FD push ebx
    c.ebx = R32(c.eax + 0x248u);  // 002595FE mov ebx, [eax+0x248]
    Push(c, c.ebp);  // 00259604 push ebp
    c.ebp = R32(c.esp + 0x58u);  // 00259605 mov ebp, [esp+0x58]
    c.ebx = c.ebx + 0xC0u;  // 00259609 add ebx, 0xC0
    CallAt(c, 0x0033ADB0, 0x00259614);  // 0025960F call 0x0033ADB0
    FstpF_a3_r18(c, c.esp + 0x58u);  // 00259614 fstp [esp+0x58]
    x87_push(c, double(F(c.esp + 0x58u)));  // 00259618 fld [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 0025961C mov ecx, [esp+0x5C]
    c.eax = c.ecx;  // 00259620 mov eax, ecx
    ua = c.eax; ub = 0x4u;
    c.eax = c.eax - 0x4u;  // 00259622 sub eax, 0x04
    FstpF_a3_r18(c, c.esp + 0x1Cu);  // 00259625 fstp [esp+0x1C]
    if (ua != ub) {  // 00259629 jz 0x00259638
        ua = c.eax; ub = 0x2u;
        c.eax = c.eax - 0x2u;  // 0025962B sub eax, 0x02
        W32(c.esp + 0xCu, 0x0u);  // 0025962E mov dword ptr [esp+0x0C], 0x00
        if (ua != ub) goto loc_00259640;  // 00259636 jnz 0x00259640
    }
    W32(c.esp + 0xCu, 0x1u);  // 00259638 mov dword ptr [esp+0x0C], 0x01
loc_00259640:
    if (int32_t(c.ecx) > 0) {  // 00259642 jle 0x0025964C
        ua = c.ecx; ub = 0x2u;
        c.xmm[0] = X86Xmm{};  // 00259647 xorps xmm0, xmm0
        if (int32_t(ua) <= int32_t(ub)) goto loc_00259654;  // 0025964A jle 0x00259654
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0025964C movss xmm0, dword ptr [0x0083EB20]
loc_00259654:
    Push(c, c.esi);  // 00259654 push esi
    Push(c, c.edi);  // 00259655 push edi
    c.ecx = c.esp + 0x34u;  // 00259656 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0025965A push ecx
    c.edx = c.ebx + 0x20u;  // 0025965B lea edx, [ebx+0x20]
    Push(c, c.edx);  // 0025965E push edx
    c.esi = c.esp + 0x54u;  // 0025965F lea esi, [esp+0x54]
    c.edi = c.esp + 0x30u;  // 00259663 lea edi, [esp+0x30]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00259667 movss [esp+0x68], xmm0
    CallAt(c, 0x002A2AF0, 0x00259672);  // 0025966D call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 00259672 xorps xmm0, xmm0
    LoadSS(c, 2, R32(c.ebp + 0x4u));  // 00259675 movss xmm2, dword ptr [ebp+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x4u);  // 0025967A subss xmm2, [ebx+0x04]
    c.xmm[1] = c.xmm[0];  // 0025967F movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 00259682 subss xmm1, [esp+0x30]
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00259688 movss [esp+0x48], xmm1
    c.xmm[1] = c.xmm[0];  // 0025968E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 00259691 subss xmm1, [esp+0x34]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00259697 movss [esp+0x4C], xmm1
    c.xmm[1] = c.xmm[0];  // 0025969D movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 002596A0 subss xmm1, [esp+0x38]
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 002596A6 movss [esp+0x50], xmm1
    LoadSS(c, 1, R32(c.ebp));  // 002596AC movss xmm1, dword ptr [ebp]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx);  // 002596B1 subss xmm1, [ebx]
    c.xmm[3] = c.xmm[2];  // 002596B5 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002596B8 mulss xmm3, xmm2
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 002596BC movss [esp+0x34], xmm2
    c.xmm[2] = c.xmm[1];  // 002596C2 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002596C5 mulss xmm2, xmm1
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002596C9 movss [esp+0x30], xmm1
    c.xmm[1] = c.xmm[0];  // 002596CF movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002596D2 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002596D6 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002596DA addss xmm3, xmm1
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 002596DE movss [esp+0x18], xmm3
    x87_push(c, double(F(c.esp + 0x18u)));  // 002596E4 fld [esp+0x18]
    c.esp = c.esp + 0x8u;  // 002596E8 add esp, 0x08
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002596EB movss [esp+0x30], xmm0
    CallAt(c, 0x0033ACF4, 0x002596F6);  // 002596F1 call 0x0033ACF4
    FstpF_a3_r18(c, c.esp + 0x18u);  // 002596F6 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002596FA fld [esp+0x18]
    LoadSS(c, 6, R32(0x83EB20u));  // 002596FE movss xmm6, dword ptr [0x0083EB20]
    FstpF_a3_r18(c, c.esp + 0x10u);  // 00259706 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 0025970A fld [0x0083EAFC]
    c.edi = Pop(c);  // 00259710 pop edi
    x87_push(c, double(F(c.esp + 0xCu)));  // 00259711 fld [esp+0x0C]
    c.esi = Pop(c);  // 00259715 pop esi
    da = ST_a3_r18(c, 0); db = ST_a3_r18(c, 1); x87_pop(c);  // 00259716 fucomip st0, st1
    { ST_a3_r18(c, 0) = ST_a3_r18(c, 0); x87_pop(c); }  // 00259718 fstp st0
    SetHigh8(c.eax, LahfOf_a3_r18(da, db));  // 0025971A lahf
    if (EvenParity_a3_r18(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0025971E jnp 0x00259756
        c.xmm[0] = c.xmm[6];  // 00259720 movaps xmm0, xmm6
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x8u);  // 00259723 divss xmm0, [esp+0x08]
        c.xmm[1] = c.xmm[0];  // 00259729 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 0025972C mulss xmm1, [esp+0x20]
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00259732 movss [esp+0x20], xmm1
        c.xmm[1] = c.xmm[0];  // 00259738 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 0025973B mulss xmm1, [esp+0x24]
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00259741 movss [esp+0x24], xmm1
        c.xmm[1] = X86Xmm{};  // 00259747 xorps xmm1, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0025974A mulss xmm0, xmm1
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0025974E movss [esp+0x28], xmm0
        goto loc_00259759;  // 00259754 jmp 0x00259759
    }
    c.xmm[1] = X86Xmm{};  // 00259756 xorps xmm1, xmm1
loc_00259759:
    x87_push(c, double(F(c.esp + 0x40u)));  // 00259759 fld [esp+0x40]
    LoadSS(c, 3, R32(c.esp + 0x34u));  // 0025975D movss xmm3, dword ptr [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00259763 fmul [esp+0x28]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x28u));  // 00259767 mulss xmm3, [esp+0x28]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 0025976D fld [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00259771 movss xmm0, dword ptr [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00259777 fmul [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0025977B mulss xmm0, [esp+0x24]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00259781 addss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00259785 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 0025978B mulss xmm0, [esp+0x20]
    { double s = ST_a3_r18(c, 0); double d = ST_a3_r18(c, 1); ST_a3_r18(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00259791 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x38u)));  // 00259793 fld [esp+0x38]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00259797 addss xmm3, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025979B fmul [esp+0x20]
    c.xmm[0] = c.xmm[3];  // 0025979F movaps xmm0, xmm3
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002597A2 movss [esp+0x08], xmm0
    c.eax = 0u;  // 002597A8 xor eax, eax
    { double s = ST_a3_r18(c, 0); double d = ST_a3_r18(c, 1); ST_a3_r18(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002597AA faddp st1, st0
    FstpF_a3_r18(c, c.esp + 0x10u);  // 002597AC fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002597B0 fld [esp+0x08]
    { ST_a3_r18(c, 0) = std::fabs(ST_a3_r18(c, 0)); }  // 002597B4 fabs
    FstpF_a3_r18(c, c.esp + 0x14u);  // 002597B6 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002597BA fld [esp+0x14]
    FstpF_a3_r18(c, c.esp + 0x18u);  // 002597BE fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002597C2 fld [esp+0x10]
    { ST_a3_r18(c, 0) = std::fabs(ST_a3_r18(c, 0)); }  // 002597C6 fabs
    FstpF_a3_r18(c, c.esp + 0x14u);  // 002597C8 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002597CC fld [esp+0x14]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002597D0 fld [esp+0x18]
    { double t = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = ST_a3_r18(c, 1); ST_a3_r18(c, 1) = t; }  // 002597D4 fxch st1
    da = ST_a3_r18(c, 0); db = ST_a3_r18(c, 1); x87_pop(c);  // 002597D6 fcomip st0, st1
    { ST_a3_r18(c, 0) = ST_a3_r18(c, 0); x87_pop(c); }  // 002597D8 fstp st0
    if (da > db) {  // 002597DA jbe 0x002597ED
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002597DC movss xmm0, dword ptr [esp+0x10]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002597E2 movss [esp+0x08], xmm0
        c.eax = 0x1u;  // 002597E8 mov eax, 0x01
    }
    c.ecx = R32(c.esp + 0xCu);  // 002597ED mov ecx, [esp+0x0C]
    if (c.ecx != 0) goto loc_00259843;  // 002597F3 jnz 0x00259843
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 002597F5 sub eax, 0x00
    if (ua == ub) goto loc_00259819;  // 002597F8 jz 0x00259819
    c.eax = c.eax - 1u;  // 002597FA dec eax
    if (c.eax != 0) {  // 002597FB jz 0x00259809
        x87_push(c, double(F(0x83EAFCu)));  // 002597FD fld [0x0083EAFC]
        c.ebp = Pop(c);  // 00259803 pop ebp
        c.ebx = Pop(c);  // 00259804 pop ebx
        c.esp = c.esp + 0x48u;  // 00259805 add esp, 0x48
        return Ret(c);  // 00259808 ret
    }
    x87_push(c, double(F(c.esp + 0x58u)));  // 00259809 fld [esp+0x58]
loc_0025980D:
    { uint32_t ea = (uint32_t)(0x83EAF4u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0025980D fmul [0x0083EAF4]
    c.ebp = Pop(c);  // 00259813 pop ebp
    c.ebx = Pop(c);  // 00259814 pop ebx
    c.esp = c.esp + 0x48u;  // 00259815 add esp, 0x48
    return Ret(c);  // 00259818 ret
loc_00259819:
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0025981C jbe 0x00259839
        x87_push(c, double(F(c.esp + 0x58u)));  // 0025981E fld [esp+0x58]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00259822 subss xmm1, xmm0
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00259826 movss xmm0, dword ptr [esp+0x1C]
        if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_0025980D;  // 0025982F jnbe 0x0025980D
        c.ebp = Pop(c);  // 00259831 pop ebp
        { double s = ST_a3_r18(c, 0); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00259832 fadd st0, st0
        c.ebx = Pop(c);  // 00259834 pop ebx
        c.esp = c.esp + 0x48u;  // 00259835 add esp, 0x48
        return Ret(c);  // 00259838 ret
    }
    x87_push(c, double(F(c.esp + 0x58u)));  // 00259839 fld [esp+0x58]
    c.ebp = Pop(c);  // 0025983D pop ebp
    c.ebx = Pop(c);  // 0025983E pop ebx
    c.esp = c.esp + 0x48u;  // 0025983F add esp, 0x48
    return Ret(c);  // 00259842 ret
loc_00259843:
    c.ecx = R32(c.esp + 0x54u);  // 00259843 mov ecx, [esp+0x54]
    LoadSS(c, 2, R32(c.ebx + 0x4u));  // 00259847 movss xmm2, dword ptr [ebx+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebp + 0x4u);  // 0025984C subss xmm2, [ebp+0x04]
    LoadSS(c, 4, R32(c.ecx + 0xF4u));  // 00259851 movss xmm4, dword ptr [ecx+0xF4]
    LoadSS(c, 5, R32(c.ecx + 0xF8u));  // 00259859 movss xmm5, dword ptr [ecx+0xF8]
    LoadSS(c, 1, R32(c.ebx));  // 00259861 movss xmm1, dword ptr [ebx]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebp);  // 00259865 subss xmm1, [ebp]
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 0025986A movss xmm0, dword ptr [ebx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x8u);  // 0025986F subss xmm0, [ebp+0x08]
    ua = R32(c.esp + 0x5Cu); ub = 0x4u;
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EBC0u));  // 00259879 mulss xmm4, [0x0083EBC0]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x83EB24u));  // 00259881 mulss xmm5, [0x0083EB24]
    c.xmm[7] = c.xmm[2];  // 00259889 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 0025988C mulss xmm7, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 00259890 mulss xmm0, xmm0
    c.xmm[2] = c.xmm[1];  // 00259894 movaps xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 00259897 addss xmm0, xmm7
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0025989B mulss xmm2, xmm1
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 0025989F movss [esp+0x10], xmm6
    W32(c.esp + 0xCu, c.xmm[6].u[0]);  // 002598A5 movss [esp+0x0C], xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002598AB addss xmm0, xmm2
    if (ua != ub) goto loc_002598EE;  // 002598AF jnz 0x002598EE
    LoadSS(c, 1, R32(c.ebp + 0x8u));  // 002598B1 movss xmm1, dword ptr [ebp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB98u);  // 002598B6 subss xmm1, [0x0083EB98]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], F(c.ebx + 0x8u));  // 002598BE addss xmm5, [ebx+0x08]
    if (!(c.xmm[5].f[0] > c.xmm[1].f[0])) goto loc_002598E4;  // 002598C6 jbe 0x002598E4
    c.xmm[1] = c.xmm[4];  // 002598C8 movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002598CB mulss xmm1, xmm4
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002598E4;  // 002598D2 jbe 0x002598E4
    x87_push(c, double(F(c.esp + 0x58u)));  // 002598D4 fld [esp+0x58]
    c.ebp = Pop(c);  // 002598D8 pop ebp
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002598D9 fmul [0x0083EC9C]
    c.ebx = Pop(c);  // 002598DF pop ebx
    c.esp = c.esp + 0x48u;  // 002598E0 add esp, 0x48
    return Ret(c);  // 002598E3 ret
loc_002598E4:
    x87_push(c, double(F(c.esp + 0x58u)));  // 002598E4 fld [esp+0x58]
    c.ebp = Pop(c);  // 002598E8 pop ebp
    c.ebx = Pop(c);  // 002598E9 pop ebx
    c.esp = c.esp + 0x48u;  // 002598EA add esp, 0x48
    return Ret(c);  // 002598ED ret
loc_002598EE:
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 002598EE sub eax, 0x00
    if (ua != ub) {  // 002598F1 jz 0x0025991E
        c.eax = c.eax - 1u;  // 002598F3 dec eax
        if (c.eax != 0) goto loc_0025994C;  // 002598F4 jnz 0x0025994C
        LoadSS(c, 0, R32(0x83EAF4u));  // 002598F6 movss xmm0, dword ptr [0x0083EAF4]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002598FE movss [esp+0x10], xmm0
        c.xmm[0] = X86Xmm{};  // 00259904 xorps xmm0, xmm0
        if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 0025990A jbe 0x00259916
            LoadSS(c, 0, R32(0x83EBA8u));  // 0025990C movss xmm0, dword ptr [0x0083EBA8]
            goto loc_00259946;  // 00259914 jmp 0x00259946
        }
        W32(c.esp + 0xCu, c.xmm[6].u[0]);  // 00259916 movss [esp+0x0C], xmm6
        goto loc_0025994C;  // 0025991C jmp 0x0025994C
    }
    c.xmm[0] = X86Xmm{};  // 0025991E xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.esp + 0x8u)) {  // 00259926 jbe 0x00259938
        LoadSS(c, 0, R32(0x83EBA8u));  // 00259928 movss xmm0, dword ptr [0x0083EBA8]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00259930 movss [esp+0x10], xmm0
        goto loc_0025993E;  // 00259936 jmp 0x0025993E
    }
    W32(c.esp + 0x10u, c.xmm[6].u[0]);  // 00259938 movss [esp+0x10], xmm6
loc_0025993E:
    LoadSS(c, 0, R32(0x83EAF4u));  // 0025993E movss xmm0, dword ptr [0x0083EAF4]
loc_00259946:
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00259946 movss [esp+0x0C], xmm0
loc_0025994C:
    x87_push(c, double(F(c.esp + 0x8u)));  // 0025994C fld [esp+0x08]
    c.ebp = Pop(c);  // 00259950 pop ebp
    { ST_a3_r18(c, 0) = std::fabs(ST_a3_r18(c, 0)); }  // 00259951 fabs
    c.ebx = Pop(c);  // 00259953 pop ebx
    FstpF_a3_r18(c, c.esp + 0x4Cu);  // 00259954 fstp [esp+0x4C]
    x87_push(c, double(F(c.esp + 0x4Cu)));  // 00259958 fld [esp+0x4C]
    FstpF_a3_r18(c, c.esp);  // 0025995C fstp [esp]
    x87_push(c, double(F(0x83EB20u)));  // 0025995F fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00259965 fsub [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00259968 fmul [esp+0x04]
    x87_push(c, double(F(c.esp + 0x8u)));  // 0025996C fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00259970 fmul [esp]
    { double s = ST_a3_r18(c, 0); double d = ST_a3_r18(c, 1); ST_a3_r18(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00259973 faddp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00259975 fmul [esp+0x50]
    { uint32_t ea = (uint32_t)(0x83ED28u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r18(c, 0); ST_a3_r18(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00259979 fmul [0x0083ED28]
    c.esp = c.esp + 0x48u;  // 0025997F add esp, 0x48
    return Ret(c);  // 00259982 ret
}

// Com_CallMethod04 (002935B0): (ecx the object, edx) its +4 method called
void Com_CallMethod04(X86Context& c) {
    c.eax = R32(c.ecx);  // 002935B0 mov eax, [ecx]
    Push(c, c.edx);  // 002935B2 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x002935B6);  // 002935B3 call [eax+0x04]
    return Ret(c);  // 002935B6 ret
}

// Com_ForEachCommand (002935F0): (edi the function) called on each command of the list at 0x93FCEC
void Com_ForEachCommand(X86Context& c) {
    Push(c, c.esi);  // 002935F0 push esi
    c.esi = R32(0x93FCECu);  // 002935F1 mov esi, [0x0093FCEC]
    if (c.esi == 0) goto loc_0029360F;  // 002935F9 jz 0x0029360F
    goto loc_00293600;  // 002935FB jmp 0x00293600
loc_00293600:
    c.eax = R32(c.esi);  // 00293600 mov eax, [esi]
    Push(c, c.eax);  // 00293602 push eax
    CallAt(c, c.edi, 0x00293605);  // 00293603 call edi
    c.esi = R32(c.esi + 0x24u);  // 00293605 mov esi, [esi+0x24]
    c.esp = c.esp + 0x4u;  // 00293608 add esp, 0x04
    if (c.esi != 0) goto loc_00293600;  // 0029360D jnz 0x00293600
loc_0029360F:
    c.esi = Pop(c);  // 0029360F pop esi
    return Ret(c);  // 00293610 ret
}

// Com_ShutdownHook (00293960): the hook at 0x940354 called with 0x947B00, then cleared
void Com_ShutdownHook(X86Context& c) {
    c.eax = R32(0x940354u);  // 00293960 mov eax, [0x00940354]
    if (c.eax != 0) {  // 00293967 jz 0x00293975
        c.ecx = R32(0x947B00u);  // 00293969 mov ecx, [0x00947B00]
        Push(c, c.ecx);  // 0029396F push ecx
        CallAt(c, c.eax, 0x00293972);  // 00293970 call eax
        c.esp = c.esp + 0x4u;  // 00293972 add esp, 0x04
    }
    W32(0x947B00u, 0x0u);  // 00293975 mov dword ptr [0x00947B00], 0x00
    W32(0x93FCB0u, 0x0u);  // 0029397F mov dword ptr [0x0093FCB0], 0x00
    W32(0x940354u, 0x0u);  // 00293989 mov dword ptr [0x00940354], 0x00
    return Ret(c);  // 00293993 ret
}

// Com_FreeLevelData (00296780): the level's data freed by the server (0x95F638)
void Com_FreeLevelData(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F638u);  // 00296780 mov ecx, [0x0095F638]
    ua = c.ecx;
    Push(c, c.esi);  // 00296788 push esi
    if (ua != 0) {  // 00296789 jz 0x002967B5
        c.eax = R32(c.ecx + 0x374u);  // 0029678B mov eax, [ecx+0x374]
        if (c.eax != 0) {  // 00296793 jz 0x002967AC
            c.eax = c.eax - 1u;  // 00296795 dec eax
            c.edx = 0u;  // 00296796 xor edx, edx
            SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0029679A setle dl
            c.edx = c.edx - 1u;  // 0029679D dec edx
            c.eax = c.eax & c.edx;  // 0029679E and eax, edx
            c.eax = R32(c.ecx + c.eax * 4 + 0x378u);  // 002967A0 mov eax, [ecx+eax*4+0x378]
            if (c.eax != 0xFFFFFFFFu) goto loc_002967BB;  // 002967AA jnz 0x002967BB
        }
        c.eax = R32(0x909948u);  // 002967AC mov eax, [0x00909948]
        if (c.eax != 0) goto loc_002967C4;  // 002967B3 jnz 0x002967C4
    }
    c.esi = Pop(c);  // 002967B5 pop esi
    return Jump(c, 0x000428D0);  // 002967B6 jmp 0x000428D0
loc_002967BB:
    c.eax = R32(0x909948u);  // 002967BB mov eax, [0x00909948]
    if (c.eax == 0) goto loc_002967D7;  // 002967C2 jz 0x002967D7
loc_002967C4:
    c.esi = R32(0x8BB764u);  // 002967C4 mov esi, [0x008BB764]
    Push(c, c.edi);  // 002967CA push edi
    c.edi = R32(c.esp + 0xCu);  // 002967CB mov edi, [esp+0x0C]
    CallAt(c, 0x00236BA0, 0x002967D4);  // 002967CF call 0x00236BA0
    c.edi = Pop(c);  // 002967D4 pop edi
loc_002967D5:
    c.esi = Pop(c);  // 002967D5 pop esi
    return Ret(c);  // 002967D6 ret
loc_002967D7:
    c.eax = R32(c.ecx + 0x374u);  // 002967D7 mov eax, [ecx+0x374]
    c.esi = R32(c.esp + 0x8u);  // 002967DD mov esi, [esp+0x08]
    c.eax = c.eax - 1u;  // 002967E1 dec eax
    c.edx = 0u;  // 002967E2 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 002967E6 setle dl
    c.edx = c.edx - 1u;  // 002967E9 dec edx
    c.eax = c.eax & c.edx;  // 002967EA and eax, edx
    c.eax = R32(c.ecx + c.eax * 4 + 0x378u);  // 002967EC mov eax, [ecx+eax*4+0x378]
    if (c.eax == 0xFFFFFFFFu) goto loc_00296813;  // 002967F6 jz 0x00296813
    if (int32_t(c.eax) < 0) goto loc_00296807;  // 002967FA jl 0x00296807
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00296807;  // 002967FF jnl 0x00296807
    c.ecx = R32(c.ecx + c.eax * 4 + 0x38u);  // 00296801 mov ecx, [ecx+eax*4+0x38]
    goto loc_00296809;  // 00296805 jmp 0x00296809
loc_00296807:
    c.ecx = 0u;  // 00296807 xor ecx, ecx
loc_00296809:
    Push(c, c.esi);  // 00296809 push esi
    CallAt(c, 0x0028BFC0, 0x0029680F);  // 0029680A call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_002967D5;  // 00296811 jnz 0x002967D5
loc_00296813:
    Push(c, c.esi);  // 00296813 push esi
    CallAt(c, 0x000428D0, 0x00296819);  // 00296814 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00296819 add esp, 0x04
    c.esi = Pop(c);  // 0029681C pop esi
    return Ret(c);  // 0029681D ret
}

// Com_ReplayConsoleLines (00299790): the console's lines (0x940400) replayed
void Com_ReplayConsoleLines(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F58Cu);  // 00299790 mov ecx, [0x0095F58C]
    c.eax = R32(0x95F588u);  // 00299796 mov eax, [0x0095F588]
    c.esp = c.esp - 0x18u;  // 0029979B sub esp, 0x18
    if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002997F7;  // 002997A0 jle 0x002997F7
loc_002997A2:
    c.eax = c.ecx;  // 002997A2 mov eax, ecx
    c.eax = c.eax & 0x3Fu;  // 002997A4 and eax, 0x3F
    c.eax = c.eax + c.eax * 2;  // 002997A7 lea eax, [eax+eax*2]
    c.edx = c.eax * 8 + 0x940400u;  // 002997AA lea edx, [eax*8+0x940400]
    c.eax = R32(c.edx);  // 002997B1 mov eax, [edx]
    W32(c.esp, c.eax);  // 002997B3 mov [esp], eax
    c.eax = R32(c.edx + 0x4u);  // 002997B6 mov eax, [edx+0x04]
    W32(c.esp + 0x4u, c.eax);  // 002997B9 mov [esp+0x04], eax
    c.eax = R32(c.edx + 0x8u);  // 002997BD mov eax, [edx+0x08]
    W32(c.esp + 0x8u, c.eax);  // 002997C0 mov [esp+0x08], eax
    c.eax = R32(c.edx + 0xCu);  // 002997C4 mov eax, [edx+0x0C]
    W32(c.esp + 0xCu, c.eax);  // 002997C7 mov [esp+0x0C], eax
    c.eax = R32(c.edx + 0x10u);  // 002997CB mov eax, [edx+0x10]
    W32(c.esp + 0x10u, c.eax);  // 002997CE mov [esp+0x10], eax
    c.eax = R32(c.edx + 0x14u);  // 002997D2 mov eax, [edx+0x14]
    c.ecx = c.ecx + 1u;  // 002997D5 inc ecx
    ua = c.eax;
    W32(0x95F58Cu, c.ecx);  // 002997D8 mov [0x0095F58C], ecx
    if (ua != 0) {  // 002997DE jz 0x002997EF
        Push(c, c.eax);  // 002997E0 push eax
        CallAt(c, 0x000428D0, 0x002997E6);  // 002997E1 call 0x000428D0
        c.ecx = R32(0x95F58Cu);  // 002997E6 mov ecx, [0x0095F58C]
        c.esp = c.esp + 0x4u;  // 002997EC add esp, 0x04
    }
    if (int32_t(R32(0x95F588u)) > int32_t(c.ecx)) goto loc_002997A2;  // 002997F5 jnle 0x002997A2
loc_002997F7:
    c.esp = c.esp + 0x18u;  // 002997F7 add esp, 0x18
    return Ret(c);  // 002997FA ret
}

// Com_FreeTree (002A7D60): (ecx the node) its children freed recursively (0x44910)
void Com_FreeTree(X86Context& c) {
    Push(c, c.esi);  // 002A7D60 push esi
    c.esi = R32(c.ecx + 0x38u);  // 002A7D61 mov esi, [ecx+0x38]
    if (c.esi != 0) {  // 002A7D66 jz 0x002A7D7B
        c.ecx = c.esi;  // 002A7D68 mov ecx, esi
        CallAt(c, 0x002A7D60, 0x002A7D6F);  // 002A7D6A call 0x002A7D60
        c.ecx = R32(0x95F568u);  // 002A7D6F mov ecx, [0x0095F568]
        Push(c, c.esi);  // 002A7D75 push esi
        CallAt(c, 0x00044910, 0x002A7D7B);  // 002A7D76 call 0x00044910
    }
    c.esi = Pop(c);  // 002A7D7B pop esi
    return Ret(c);  // 002A7D7C ret
}

// Com_CallImport24 (002A97F0): (two arguments) the import at 0x929C24 called
void Com_CallImport24(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002A97F0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002A97F4 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002A97F8 push eax
    Push(c, c.ecx);  // 002A97F9 push ecx
    CallAt(c, R32(0x929C24u), 0x002A9800);  // 002A97FA call [0x00929C24]
    c.esp = c.esp + 0x8u;  // 002A9800 add esp, 0x08
    return Ret(c);  // 002A9803 ret
}

// Com_CallImport10 (002A9810): (two arguments) the import at 0x929B10 called
void Com_CallImport10(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 002A9810 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 002A9814 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 002A9818 push eax
    Push(c, c.ecx);  // 002A9819 push ecx
    CallAt(c, R32(0x929B10u), 0x002A9820);  // 002A981A call [0x00929B10]
    c.esp = c.esp + 0x8u;  // 002A9820 add esp, 0x08
    return Ret(c);  // 002A9823 ret
}

// Com_CallImport38 (002A9830): (eax) the import at 0x933E38 called
void Com_CallImport38(X86Context& c) {
    Push(c, c.eax);  // 002A9830 push eax
    CallAt(c, R32(0x933E38u), 0x002A9837);  // 002A9831 call [0x00933E38]
    c.esp = c.esp + 0x4u;  // 002A9837 add esp, 0x04
    return Ret(c);  // 002A983A ret
}

// Com_CallImport138 (002A9840): (eax) the import at 0x92F138 called
void Com_CallImport138(X86Context& c) {
    Push(c, c.eax);  // 002A9840 push eax
    CallAt(c, R32(0x92F138u), 0x002A9847);  // 002A9841 call [0x0092F138]
    c.esp = c.esp + 0x4u;  // 002A9847 add esp, 0x04
    return Ret(c);  // 002A984A ret
}

// Cmd_FreeAliases (002B1D50): the aliases at 0x929B04 freed
void Cmd_FreeAliases(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x929B04u);  // 002B1D50 mov eax, [0x00929B04]
    ua = c.eax;
    Push(c, c.esi);  // 002B1D57 push esi
    if (ua == 0) goto loc_002B1D84;  // 002B1D58 jz 0x002B1D84
    c.ebx = c.ebx;  // 002B1D5A lea ebx, [ebx]
loc_002B1D60:
    c.esi = c.eax;  // 002B1D60 mov esi, eax
    c.eax = R32(c.eax);  // 002B1D62 mov eax, [eax]
    W32(0x929B04u, c.eax);  // 002B1D64 mov [0x00929B04], eax
    c.ecx = R32(c.esi + 0x4u);  // 002B1D69 mov ecx, [esi+0x04]
    Push(c, c.ecx);  // 002B1D6C push ecx
    CallAt(c, 0x000428D0, 0x002B1D72);  // 002B1D6D call 0x000428D0
    Push(c, c.esi);  // 002B1D72 push esi
    CallAt(c, 0x000428D0, 0x002B1D78);  // 002B1D73 call 0x000428D0
    c.eax = R32(0x929B04u);  // 002B1D78 mov eax, [0x00929B04]
    c.esp = c.esp + 0x8u;  // 002B1D7D add esp, 0x08
    if (c.eax != 0) goto loc_002B1D60;  // 002B1D82 jnz 0x002B1D60
loc_002B1D84:
    c.eax = R32(0x9284E4u);  // 002B1D84 mov eax, [0x009284E4]
    if (c.eax == 0) goto loc_002B1DB5;  // 002B1D8B jz 0x002B1DB5
    c.ecx = c.ecx;  // 002B1D8D lea ecx, [ecx]
loc_002B1D90:
    c.edx = R32(c.eax);  // 002B1D90 mov edx, [eax]
    c.esi = c.eax;  // 002B1D92 mov esi, eax
    W32(0x9284E4u, c.edx);  // 002B1D94 mov [0x009284E4], edx
    c.eax = R32(c.esi + 0x4u);  // 002B1D9A mov eax, [esi+0x04]
    Push(c, c.eax);  // 002B1D9D push eax
    CallAt(c, 0x000428D0, 0x002B1DA3);  // 002B1D9E call 0x000428D0
    Push(c, c.esi);  // 002B1DA3 push esi
    CallAt(c, 0x000428D0, 0x002B1DA9);  // 002B1DA4 call 0x000428D0
    c.eax = R32(0x9284E4u);  // 002B1DA9 mov eax, [0x009284E4]
    c.esp = c.esp + 0x8u;  // 002B1DAE add esp, 0x08
    if (c.eax != 0) goto loc_002B1D90;  // 002B1DB3 jnz 0x002B1D90
loc_002B1DB5:
    c.esi = Pop(c);  // 002B1DB5 pop esi
    return Ret(c);  // 002B1DB6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002239C0) { decomp::CL_LiveSessionEnd(ctx); }
DECOMP_FUNC(00223A20) { decomp::CL_LiveSessionAbort(ctx); }
DECOMP_FUNC(00223A70) { decomp::CL_LiveSessionLeave(ctx); }
DECOMP_FUNC(00224510) { decomp::UI_LiveMenuUpdate2(ctx); }
DECOMP_FUNC(00224610) { decomp::UI_LiveMenuOpen(ctx); }
DECOMP_FUNC(00224760) { decomp::UI_LiveMenuOpen2(ctx); }
DECOMP_FUNC(00248C60) { decomp::Com_ForEachHandle(ctx); }
DECOMP_FUNC(0024EB50) { decomp::G_ResetPlayerState(ctx); }
DECOMP_FUNC(002595F0) { decomp::G_ComputeViewAngles(ctx); }
DECOMP_FUNC(002935B0) { decomp::Com_CallMethod04(ctx); }
DECOMP_FUNC(002935F0) { decomp::Com_ForEachCommand(ctx); }
DECOMP_FUNC(00293960) { decomp::Com_ShutdownHook(ctx); }
DECOMP_FUNC(00296780) { decomp::Com_FreeLevelData(ctx); }
DECOMP_FUNC(00299790) { decomp::Com_ReplayConsoleLines(ctx); }
DECOMP_FUNC(002A7D60) { decomp::Com_FreeTree(ctx); }
DECOMP_FUNC(002A97F0) { decomp::Com_CallImport24(ctx); }
DECOMP_FUNC(002A9810) { decomp::Com_CallImport10(ctx); }
DECOMP_FUNC(002A9830) { decomp::Com_CallImport38(ctx); }
DECOMP_FUNC(002A9840) { decomp::Com_CallImport138(ctx); }
DECOMP_FUNC(002B1D50) { decomp::Cmd_FreeAliases(ctx); }
