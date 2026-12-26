// script / MONS1 mission section, agent 2 round 41: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_mons1_IsSet_AA3CDDDE_Default_AA3CDDDE_targetname (006E9500): calls ScrField_IsSet_AA3CDDDE, ScrField_Default_AA3CDDDE, the script interface's 0x176B0, ScrField_h6e62eedd_IsDefined, ScrField_h6e62eedd, Scr_Wait, ScrField_h6e62eedd, ScrField_Default_AA3CDDDE, ScrField_script_delay_IsDefined, ScrField_script_delay (2 times), the script interface's Scr_RandomFloat, Scr_Wait, ScrField_script_delay_min_IsDefined, ScrField_script_delay_max_IsDefined, ScrField_script_delay_max, ScrField_script_delay_min (2 times), the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_ForceSpawn, ScrField_Default_AA3CDDDE, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_IsAlive, Scr_WaitTill, the script interface's GScr_IsAlive, ScrCall_ScrEnt_GetTarget, ScrCall_ScrEnt_GetTarget ("targetname"), Scr_GetNodeArray, the script interface's Scr_RandomInt, the script interface's ScrSentient_SetFloat_18, DynArray_ReserveInt0_PROLOGUE, Scr_StartThread_ent_str_f_ORAN_4B0AE0, Scr_Free, the script interface's GScr_IsAlive, Scr_WaitTill, Scr_WaitFrames; sets to 1 the bytes +0x54, +0x50 of an object it holds (the level object for a notify); threads of BroScr_FollowNodeChain; in an SEH frame, its script strings released
void BroLvl_mons1_IsSet_AA3CDDDE_Default_AA3CDDDE_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E9500 push 0xFFFFFFFF
    Push(c, 0x360D8Au);  // 006E9502 push 0x360D8A
    c.eax = R32(c.fs_base);  // 006E9507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E950D push eax
    W32(c.fs_base, c.esp);  // 006E950E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006E9515 sub esp, 0x38
    Push(c, c.ebx);  // 006E9518 push ebx
    Push(c, c.ebp);  // 006E9519 push ebp
    Push(c, c.esi);  // 006E951A push esi
    c.esi = R32(c.esp + 0x54u);  // 006E951B mov esi, [esp+0x54]
    Push(c, c.edi);  // 006E951F push edi
    Push(c, c.ecx);  // 006E9520 push ecx
    c.eax = c.esp;  // 006E9521 mov eax, esp
    W32(c.eax, c.esi);  // 006E9523 mov [eax], esi
    c.eax = c.esp + 0x14u;  // 006E9525 lea eax, [esp+0x14]
    W32(c.esp + 0x38u, c.esp);  // 006E9529 mov [esp+0x38], esp
    Push(c, c.eax);  // 006E952D push eax
    CallAt(c, 0x0012C360, 0x006E9533);  // 006E952E call 0x0012C360
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006E9533 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006E9535 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 006E953A jnz 0x006E9550
        Push(c, c.ecx);  // 006E953C push ecx
        c.eax = c.esp;  // 006E953D mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 006E953F mov [esp+0x38], esp
        W32(c.eax, c.esi);  // 006E9543 mov [eax], esi
        CallAt(c, 0x0012C310, 0x006E954A);  // 006E9545 call 0x0012C310
        c.esp = c.esp + 0x4u;  // 006E954A add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 006E954D mov byte ptr [eax], 0x01
    }
    c.ebp = R32(c.esp + 0x78u);  // 006E9550 mov ebp, [esp+0x78]
    if (uint32_t(R8(c.ebp)) != 0x0u) goto loc_006E98B0;  // 006E9558 jnz 0x006E98B0
    c.edi = c.edi;  // 006E955E mov edi, edi
loc_006E9560:
    Push(c, 0x2u);  // 006E9560 push 0x02
    Push(c, c.esi);  // 006E9562 push esi
    CallAt(c, R32(0x922B8Cu), 0x006E9569);  // 006E9563 call [0x00922B8C]
    c.esp = c.esp + 0x4u;  // 006E9569 add esp, 0x04
    c.eax = c.esp;  // 006E956C mov eax, esp
    c.ecx = c.esp + 0x14u;  // 006E956E lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.esp);  // 006E9572 mov [esp+0x24], esp
    Push(c, c.ecx);  // 006E9576 push ecx
    W32(c.eax, c.esi);  // 006E9577 mov [eax], esi
    CallAt(c, 0x00193280, 0x006E957E);  // 006E9579 call 0x00193280
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E957E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006E9580 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 006E9585 push ecx
    c.eax = c.esp;  // 006E9586 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006E9588 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006E958C mov [eax], esi
    if (ua != 0) {  // 006E958E jz 0x006E95C3
        CallAt(c, 0x00193230, 0x006E9595);  // 006E9590 call 0x00193230
        c.edx = R32(c.eax);  // 006E9595 mov edx, [eax]
        c.eax = c.edx;  // 006E9597 mov eax, edx
        Push(c, c.eax);  // 006E9599 push eax
        W32(c.esp + 0x20u, c.edx);  // 006E959A mov [esp+0x20], edx
        CallAt(c, 0x0011E4F0, 0x006E95A3);  // 006E959E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006E95A3 add esp, 0x04
        c.eax = c.esp;  // 006E95A6 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 006E95A8 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 006E95AC mov [eax], esi
        CallAt(c, 0x00193230, 0x006E95B3);  // 006E95AE call 0x00193230
        c.ecx = R32(0x922EA4u);  // 006E95B3 mov ecx, [0x00922EA4]
        c.esp = c.esp + 0x4u;  // 006E95B9 add esp, 0x04
        W32(c.eax, c.ecx);  // 006E95BC mov [eax], ecx
        goto loc_006E96EA;  // 006E95BE jmp 0x006E96EA
    }
    CallAt(c, 0x0012C310, 0x006E95C8);  // 006E95C3 call 0x0012C310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E95C8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006E95CA add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_006E96EA;  // 006E95CF jnz 0x006E96EA
    Push(c, c.ecx);  // 006E95D5 push ecx
    c.eax = c.esp;  // 006E95D6 mov eax, esp
    c.edx = c.esp + 0x15u;  // 006E95D8 lea edx, [esp+0x15]
    W32(c.esp + 0x24u, c.esp);  // 006E95DC mov [esp+0x24], esp
    Push(c, c.edx);  // 006E95E0 push edx
    W32(c.eax, c.esi);  // 006E95E1 mov [eax], esi
    CallAt(c, 0x00190EC0, 0x006E95E8);  // 006E95E3 call 0x00190EC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E95E8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006E95EA add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 006E95EF push ecx
    c.eax = c.esp;  // 006E95F0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006E95F2 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006E95F6 mov [eax], esi
    if (ua != 0) {  // 006E95F8 jz 0x006E9643
        CallAt(c, 0x00190E70, 0x006E95FF);  // 006E95FA call 0x00190E70
        c.eax = R32(c.eax);  // 006E95FF mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 006E9601 mov [esp+0x20], eax
        c.eax = c.esp;  // 006E9605 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 006E9607 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 006E960B mov [eax], esi
        CallAt(c, 0x00190E70, 0x006E9612);  // 006E960D call 0x00190E70
        c.ecx = R32(c.esp + 0x20u);  // 006E9612 mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 006E9616 push ecx
        c.edi = c.eax;  // 006E9617 mov edi, eax
        CallAt(c, R32(0x922230u), 0x006E961F);  // 006E9619 call [0x00922230]
        c.edx = R32(c.edi);  // 006E961F mov edx, [edi]
        W32(c.esp + 0x28u, c.edx);  // 006E9621 mov [esp+0x28], edx
        x87_push(c, double(F(c.esp + 0x28u)));  // 006E9625 fld [esp+0x28]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 006E9629 fadd st0, st1
        FstpF(c, c.esp + 0x2Cu);  // 006E962B fstp [esp+0x2C]
        c.eax = R32(c.esp + 0x2Cu);  // 006E962F mov eax, [esp+0x2C]
        Push(c, c.eax);  // 006E9633 push eax
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006E9634 fstp st0
        CallAt(c, 0x0011E4F0, 0x006E963B);  // 006E9636 call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 006E963B add esp, 0x0C
        goto loc_006E96EA;  // 006E963E jmp 0x006E96EA
    }
    c.ecx = c.esp + 0x16u;  // 006E9643 lea ecx, [esp+0x16]
    Push(c, c.ecx);  // 006E9647 push ecx
    CallAt(c, 0x00190540, 0x006E964D);  // 006E9648 call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E964D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006E964F add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_006E96EA;  // 006E9654 jz 0x006E96EA
    Push(c, c.ecx);  // 006E965A push ecx
    c.eax = c.esp;  // 006E965B mov eax, esp
    c.edx = c.esp + 0x17u;  // 006E965D lea edx, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 006E9661 mov [esp+0x24], esp
    Push(c, c.edx);  // 006E9665 push edx
    W32(c.eax, c.esi);  // 006E9666 mov [eax], esi
    CallAt(c, 0x0018FB60, 0x006E966D);  // 006E9668 call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006E966D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006E966F add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_006E96EA;  // 006E9674 jz 0x006E96EA
    Push(c, c.ecx);  // 006E9676 push ecx
    c.eax = c.esp;  // 006E9677 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006E9679 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006E967D mov [eax], esi
    CallAt(c, 0x0018FB10, 0x006E9684);  // 006E967F call 0x0018FB10
    LoadSS(c, 0, R32(c.eax));  // 006E9684 movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 006E9688 mov eax, esp
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006E968A movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.esp);  // 006E9690 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006E9694 mov [eax], esi
    CallAt(c, 0x001904F0, 0x006E969B);  // 006E9696 call 0x001904F0
    LoadSS(c, 0, R32(c.eax));  // 006E969B movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 006E969F mov eax, esp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006E96A1 movss [esp+0x30], xmm0
    W32(c.esp + 0x24u, c.esp);  // 006E96A7 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006E96AB mov [eax], esi
    CallAt(c, 0x001904F0, 0x006E96B2);  // 006E96AD call 0x001904F0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 006E96B2 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 006E96B8 subss xmm0, [esp+0x30]
    c.edi = c.eax;  // 006E96BE mov edi, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006E96C0 movss [esp], xmm0
    CallAt(c, R32(0x922230u), 0x006E96CB);  // 006E96C5 call [0x00922230]
    c.eax = R32(c.edi);  // 006E96CB mov eax, [edi]
    W32(c.esp + 0x24u, c.eax);  // 006E96CD mov [esp+0x24], eax
    x87_push(c, double(F(c.esp + 0x24u)));  // 006E96D1 fld [esp+0x24]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 006E96D5 fadd st0, st1
    FstpF(c, c.esp + 0x34u);  // 006E96D7 fstp [esp+0x34]
    c.ecx = R32(c.esp + 0x34u);  // 006E96DB mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 006E96DF push ecx
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006E96E0 fstp st0
    CallAt(c, 0x0011E4F0, 0x006E96E7);  // 006E96E2 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006E96E7 add esp, 0x08
loc_006E96EA:
    if (uint32_t(R8(c.ebp)) != 0x0u) goto loc_006E989B;  // 006E96EE jnz 0x006E989B
    c.edx = R32(c.esp + 0x7Cu);  // 006E96F4 mov edx, [esp+0x7C]
    Push(c, c.edx);  // 006E96F8 push edx
    Push(c, c.esi);  // 006E96F9 push esi
    CallAt(c, R32(0x922520u), 0x006E9700);  // 006E96FA call [0x00922520]
    c.esp = c.esp + 0x4u;  // 006E9700 add esp, 0x04
    c.edi = c.eax;  // 006E9703 mov edi, eax
    c.eax = c.esp;  // 006E9705 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006E9707 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006E970B mov [eax], esi
    CallAt(c, 0x0012C310, 0x006E9712);  // 006E970D call 0x0012C310
    W8(c.eax, uint8_t(0x0u));  // 006E9712 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x78u);  // 006E9715 mov eax, [esp+0x78]
    Push(c, c.eax);  // 006E9719 push eax
    c.ecx = c.esp + 0x70u;  // 006E971A lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 006E971E push ecx
    c.edx = c.esp + 0x68u;  // 006E971F lea edx, [esp+0x68]
    Push(c, c.edx);  // 006E9723 push edx
    Push(c, 0x54E3B2B6u);  // 006E9724 push 0x54E3B2B6
    Push(c, c.edi);  // 006E9729 push edi
    CallAt(c, R32(0x9224C0u), 0x006E9730);  // 006E972A call [0x009224C0]
    Push(c, c.edi);  // 006E9730 push edi
    CallAt(c, R32(0x922210u), 0x006E9737);  // 006E9731 call [0x00922210]
    c.esp = c.esp + 0x1Cu;  // 006E9737 add esp, 0x1C
    if (c.eax != 0) {  // 006E973C jz 0x006E9755
        c.eax = 0x54E3B2B6u;  // 006E973E mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 006E9743 push eax
        Push(c, c.ecx);  // 006E9744 push ecx
        c.eax = c.esp;  // 006E9745 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 006E9747 mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 006E974B mov [eax], edi
        CallAt(c, 0x0011E570, 0x006E9752);  // 006E974D call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006E9752 add esp, 0x08
    }
    Push(c, c.edi);  // 006E9755 push edi
    CallAt(c, R32(0x922210u), 0x006E975C);  // 006E9756 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E975C add esp, 0x04
    if (c.eax == 0) goto loc_006E9876;  // 006E9761 jz 0x006E9876
    c.eax = c.esp + 0x34u;  // 006E9767 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006E976B push eax
    c.ecx = c.esp + 0x5Cu;  // 006E976C lea ecx, [esp+0x5C]
    CallAt(c, 0x00119E50, 0x006E9775);  // 006E9770 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x34u;  // 006E9778 lea ecx, [esp+0x34]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006E977C setnz bl
    CallAt(c, 0x0011D640, 0x006E9784);  // 006E977F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006E9876;  // 006E9786 jz 0x006E9876
    c.ebx = 0u;  // 006E978C xor ebx, ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 006E978E mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 006E9792 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 006E9796 mov [esp+0x44], ebx
    Push(c, 0x82DDA8u);  // 006E979A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006E979F lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebx);  // 006E97A3 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x006E97AC);  // 006E97A7 call 0x0011EB50
    c.ecx = c.esp + 0x38u;  // 006E97AC lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006E97B0 push ecx
    c.ecx = c.esp + 0x5Cu;  // 006E97B1 lea ecx, [esp+0x5C]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 006E97B5 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x00119E50, 0x006E97BF);  // 006E97BA call 0x00119E50
    c.edx = c.esp + 0x3Cu;  // 006E97BF lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006E97C3 push edx
    c.ecx = c.esp + 0x18u;  // 006E97C4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006E97C8 push ecx
    Push(c, c.eax);  // 006E97C9 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 006E97CA mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011F1B0, 0x006E97D4);  // 006E97CF call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 006E97D4 add esp, 0x0C
    c.ecx = c.esp + 0x38u;  // 006E97D7 lea ecx, [esp+0x38]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006E97DB mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x006E97E5);  // 006E97E0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006E97E5 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 006E97E9 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x006E97F2);  // 006E97ED call 0x0011D640
    c.eax = R32(c.esp + 0x44u);  // 006E97F2 mov eax, [esp+0x44]
    if (int32_t(c.eax) > int32_t(c.ebx)) {  // 006E97F8 jle 0x006E985D
        Push(c, c.eax);  // 006E97FA push eax
        CallAt(c, R32(0x92222Cu), 0x006E9801);  // 006E97FB call [0x0092222C]
        Push(c, 0x42000000u);  // 006E9801 push 0x42000000
        Push(c, c.edi);  // 006E9806 push edi
        c.ebp = c.eax;  // 006E9807 mov ebp, eax
        CallAt(c, R32(0x922DF4u), 0x006E980F);  // 006E9809 call [0x00922DF4]
        c.eax = R32(c.esp + 0x50u);  // 006E980F mov eax, [esp+0x50]
        c.esp = c.esp + 0xCu;  // 006E9813 add esp, 0x0C
        if (c.ebp >= c.eax) {  // 006E9818 jb 0x006E982B
            c.eax = c.ebp + 0x4u;  // 006E981A lea eax, [ebp+0x04]
            Push(c, c.eax);  // 006E981D push eax
            c.ecx = c.ebp + 0x1u;  // 006E981E lea ecx, [ebp+0x01]
            Push(c, c.ecx);  // 006E9821 push ecx
            c.ecx = c.esp + 0x44u;  // 006E9822 lea ecx, [esp+0x44]
            CallAt(c, 0x0045D480, 0x006E982B);  // 006E9826 call 0x0045D480
        }
        c.edx = R32(c.esp + 0x3Cu);  // 006E982B mov edx, [esp+0x3C]
        Push(c, 0x922E90u);  // 006E982F push 0x922E90
        c.eax = c.edx + c.ebp * 4;  // 006E9834 lea eax, [edx+ebp*4]
        Push(c, c.eax);  // 006E9837 push eax
        Push(c, c.ecx);  // 006E9838 push ecx
        c.eax = c.esp;  // 006E9839 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 006E983B mov [esp+0x2C], esp
        Push(c, 0x13B880u);  // 006E983F push 0x13B880
        Push(c, 0x0u);  // 006E9844 push 0x00
        Push(c, 0x0u);  // 006E9846 push 0x00
        Push(c, 0x0u);  // 006E9848 push 0x00
        Push(c, 0x0u);  // 006E984A push 0x00
        W32(c.eax, c.edi);  // 006E984C mov [eax], edi
        CallAt(c, 0x004B0AE0, 0x006E9853);  // 006E984E call 0x004B0AE0
        c.ebp = R32(c.esp + 0x98u);  // 006E9853 mov ebp, [esp+0x98]
        c.esp = c.esp + 0x20u;  // 006E985A add esp, 0x20
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006E985D mov eax, [esp+0x3C]
    ua = c.eax;
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006E9863 mov dword ptr [esp+0x50], 0xFFFFFFFF
    if (ua == 0) goto loc_006E9876;  // 006E986B jz 0x006E9876
    Push(c, c.eax);  // 006E986D push eax
    CallAt(c, 0x002F5E10, 0x006E9873);  // 006E986E call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006E9873 add esp, 0x04
loc_006E9876:
    Push(c, c.edi);  // 006E9876 push edi
    CallAt(c, R32(0x922210u), 0x006E987D);  // 006E9877 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006E987D add esp, 0x04
    if (c.eax == 0) goto loc_006E989B;  // 006E9882 jz 0x006E989B
    c.eax = 0x6730AE8u;  // 006E9884 mov eax, 0x6730AE8
    Push(c, c.eax);  // 006E9889 push eax
    Push(c, c.ecx);  // 006E988A push ecx
    c.eax = c.esp;  // 006E988B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006E988D mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 006E9891 mov [eax], edi
    CallAt(c, 0x0011E570, 0x006E9898);  // 006E9893 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006E9898 add esp, 0x08
loc_006E989B:
    Push(c, 0x0u);  // 006E989B push 0x00
    CallAt(c, 0x0011E540, 0x006E98A2);  // 006E989D call 0x0011E540
    SetLow8(c.eax, uint32_t(R8(c.ebp)));  // 006E98A2 mov al, byte ptr [ebp]
    c.esp = c.esp + 0x4u;  // 006E98A5 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006E9560;  // 006E98AA jz 0x006E9560
loc_006E98B0:
    c.ecx = R32(c.esp + 0x48u);  // 006E98B0 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 006E98B4 pop edi
    c.esi = Pop(c);  // 006E98B5 pop esi
    c.ebp = Pop(c);  // 006E98B6 pop ebp
    W32(c.fs_base, c.ecx);  // 006E98B7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E98BE pop ebx
    c.esp = c.esp + 0x44u;  // 006E98BF add esp, 0x44
    return Ret(c);  // 006E98C2 ret
}

// BroLvl_mons1_RandomBoneHits_6ED1D0 (006ED1D0): calls Scr_EndOnString ("death"), the script interface's GScr_IsSentient, the script interface's GScr_IsAlive, ScrField_C8CE86D6_MONS1 (2 times), the script interface's Scr_RandomFloat, Scr_Wait, DynArray_ReserveString_PROLOGUE, DynArray_ReserveString_PROLOGUE ("Bip01 R Thigh"), DynArray_ReserveString_PROLOGUE ("Bip01 Head"), DynArray_ReserveString_PROLOGUE ("Bip01 L Thigh"), DynArray_ReserveString_PROLOGUE ("Bip01 Pelvis"), DynArray_ReserveString_PROLOGUE ("Bip01 R Forearm"), the script interface's Scr_RandomInt ("Bip01 L Clavicle"), the script interface's Scr_RandomInt, DynArray_ReserveString_PROLOGUE, the script interface's GScr_GetTagOrigin, Scr_StartThread_ent_vec_PROLOGUE, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_gela_RandomBoneHits, 0x005D2020, of GELA)
void BroLvl_mons1_RandomBoneHits_6ED1D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006ED1D0 push 0xFFFFFFFF
    Push(c, 0x361017u);  // 006ED1D2 push 0x361017
    c.eax = R32(c.fs_base);  // 006ED1D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006ED1DD push eax
    W32(c.fs_base, c.esp);  // 006ED1DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006ED1E5 sub esp, 0x28
    Push(c, c.ebx);  // 006ED1E8 push ebx
    c.ebx = R32(c.esp + 0x3Cu);  // 006ED1E9 mov ebx, [esp+0x3C]
    Push(c, c.ebp);  // 006ED1ED push ebp
    Push(c, c.esi);  // 006ED1EE push esi
    Push(c, c.edi);  // 006ED1EF push edi
    Push(c, 0x831F60u);  // 006ED1F0 push 0x831F60
    Push(c, c.ecx);  // 006ED1F5 push ecx
    c.eax = c.esp;  // 006ED1F6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006ED1F8 mov [esp+0x18], esp
    W32(c.eax, c.ebx);  // 006ED1FC mov [eax], ebx
    CallAt(c, 0x0011D930, 0x006ED203);  // 006ED1FE call 0x0011D930
    Push(c, c.ebx);  // 006ED203 push ebx
    CallAt(c, R32(0x922220u), 0x006ED20A);  // 006ED204 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 006ED20A add esp, 0x0C
    if (c.eax == 0) goto loc_006ED4DD;  // 006ED20F jz 0x006ED4DD
    Push(c, c.ebx);  // 006ED215 push ebx
    CallAt(c, R32(0x922210u), 0x006ED21C);  // 006ED216 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006ED21C add esp, 0x04
    if (c.eax == 0) goto loc_006ED4DD;  // 006ED221 jz 0x006ED4DD
    Push(c, c.ecx);  // 006ED227 push ecx
    c.eax = c.esp;  // 006ED228 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006ED22A mov [esp+0x4C], esp
    W32(c.eax, c.ebx);  // 006ED22E mov [eax], ebx
    CallAt(c, 0x006DFEB0, 0x006ED235);  // 006ED230 call 0x006DFEB0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006ED235 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006ED237 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_006ED4DD;  // 006ED23C jnz 0x006ED4DD
    Push(c, c.ecx);  // 006ED242 push ecx
    c.eax = c.esp;  // 006ED243 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006ED245 mov [esp+0x4C], esp
    W32(c.eax, c.ebx);  // 006ED249 mov [eax], ebx
    CallAt(c, 0x006DFEB0, 0x006ED250);  // 006ED24B call 0x006DFEB0
    c.ecx = R32(c.esp + 0x54u);  // 006ED250 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x4u;  // 006ED254 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 006ED257 mov byte ptr [eax], 0x01
    W32(c.esp + 0x48u, c.ecx);  // 006ED25A mov [esp+0x48], ecx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 006ED25E movss xmm0, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006ED26B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006ED26F jnp 0x006ED283
        Push(c, c.ecx);  // 006ED271 push ecx
        CallAt(c, R32(0x922230u), 0x006ED278);  // 006ED272 call [0x00922230]
        FstpF(c, c.esp);  // 006ED278 fstp [esp]
        CallAt(c, 0x0011E4F0, 0x006ED280);  // 006ED27B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006ED280 add esp, 0x04
    }
    c.esi = 0u;  // 006ED283 xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 006ED285 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 006ED289 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 006ED28D mov [esp+0x1C], esi
    Push(c, 0x4u);  // 006ED291 push 0x04
    Push(c, 0x1u);  // 006ED293 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 006ED295 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.esi);  // 006ED299 mov [esp+0x48], esi
    CallAt(c, 0x0045C2E0, 0x006ED2A2);  // 006ED29D call 0x0045C2E0
    c.edi = R32(c.esp + 0x14u);  // 006ED2A2 mov edi, [esp+0x14]
    Push(c, 0x83C69Cu);  // 006ED2A6 push 0x83C69C
    c.ecx = c.edi;  // 006ED2AB mov ecx, edi
    CallAt(c, 0x0011DD20, 0x006ED2B2);  // 006ED2AD call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x1u) {  // 006ED2B7 jnbe 0x006ED2CA
        Push(c, 0x5u);  // 006ED2B9 push 0x05
        Push(c, 0x2u);  // 006ED2BB push 0x02
        c.ecx = c.esp + 0x1Cu;  // 006ED2BD lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006ED2C6);  // 006ED2C1 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 006ED2C6 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x4u;  // 006ED2CA lea ecx, [edi+0x04]
    Push(c, 0x83C714u);  // 006ED2CD push 0x83C714
    CallAt(c, 0x0011DD20, 0x006ED2D7);  // 006ED2D2 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x2u) {  // 006ED2DC jnbe 0x006ED2EF
        Push(c, 0x6u);  // 006ED2DE push 0x06
        Push(c, 0x3u);  // 006ED2E0 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 006ED2E2 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006ED2EB);  // 006ED2E6 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 006ED2EB mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x8u;  // 006ED2EF lea ecx, [edi+0x08]
    Push(c, 0x83C6BCu);  // 006ED2F2 push 0x83C6BC
    CallAt(c, 0x0011DD20, 0x006ED2FC);  // 006ED2F7 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x3u) {  // 006ED301 jnbe 0x006ED314
        Push(c, 0x7u);  // 006ED303 push 0x07
        Push(c, 0x4u);  // 006ED305 push 0x04
        c.ecx = c.esp + 0x1Cu;  // 006ED307 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006ED310);  // 006ED30B call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 006ED310 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0xCu;  // 006ED314 lea ecx, [edi+0x0C]
    Push(c, 0x832A30u);  // 006ED317 push 0x832A30
    CallAt(c, 0x0011DD20, 0x006ED321);  // 006ED31C call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x4u) {  // 006ED326 jnbe 0x006ED339
        Push(c, 0x8u);  // 006ED328 push 0x08
        Push(c, 0x5u);  // 006ED32A push 0x05
        c.ecx = c.esp + 0x1Cu;  // 006ED32C lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006ED335);  // 006ED330 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 006ED335 mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x10u;  // 006ED339 lea ecx, [edi+0x10]
    Push(c, 0x83C6CCu);  // 006ED33C push 0x83C6CC
    CallAt(c, 0x0011DD20, 0x006ED346);  // 006ED341 call 0x0011DD20
    if (R32(c.esp + 0x1Cu) <= 0x5u) {  // 006ED34B jnbe 0x006ED35E
        Push(c, 0x9u);  // 006ED34D push 0x09
        Push(c, 0x6u);  // 006ED34F push 0x06
        c.ecx = c.esp + 0x1Cu;  // 006ED351 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006ED35A);  // 006ED355 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 006ED35A mov edi, [esp+0x14]
    }
    c.ecx = c.edi + 0x14u;  // 006ED35E lea ecx, [edi+0x14]
    Push(c, 0x7F9D10u);  // 006ED361 push 0x7F9D10
    CallAt(c, 0x0011DD20, 0x006ED36B);  // 006ED366 call 0x0011DD20
    Push(c, 0x5u);  // 006ED36B push 0x05
    CallAt(c, R32(0x92222Cu), 0x006ED373);  // 006ED36D call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 006ED373 add eax, 0x03
    c.ecx = 0u;  // 006ED376 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006ED378 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 006ED37D setnle cl
    c.eax = c.ecx;  // 006ED380 mov eax, ecx
    if (c.eax == c.esi) goto loc_006ED45B;  // 006ED384 jz 0x006ED45B
    c.ebx = c.ebx;  // 006ED38A lea ebx, [ebx]
loc_006ED390:
    c.edx = R32(c.esp + 0x1Cu);  // 006ED390 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 006ED394 push edx
    CallAt(c, R32(0x92222Cu), 0x006ED39B);  // 006ED395 call [0x0092222C]
    c.ebp = c.eax;  // 006ED39B mov ebp, eax
    c.eax = R32(c.esp + 0x20u);  // 006ED39D mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006ED3A1 add esp, 0x04
    if (c.ebp >= c.eax) {  // 006ED3A6 jb 0x006ED3BD
        c.eax = c.ebp + 0x4u;  // 006ED3A8 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 006ED3AB push eax
        c.ecx = c.ebp + 0x1u;  // 006ED3AC lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 006ED3AF push ecx
        c.ecx = c.esp + 0x1Cu;  // 006ED3B0 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x006ED3B9);  // 006ED3B4 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 006ED3B9 mov edi, [esp+0x14]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 006ED3BD movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.edi + c.ebp * 4;  // 006ED3C5 lea eax, [edi+ebp*4]
    Push(c, c.eax);  // 006ED3C8 push eax
    c.edx = c.esp + 0x24u;  // 006ED3C9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006ED3CD push edx
    Push(c, c.ebx);  // 006ED3CE push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006ED3CF movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006ED3D5 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006ED3DB movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x006ED3E7);  // 006ED3E1 call [0x0092261C]
    c.eax = R32(c.esp + 0x2Cu);  // 006ED3E7 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 006ED3EB mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 006ED3EF mov edx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 006ED3F3 add esp, 0x0C
    W32(c.esp + 0x2Cu, c.eax);  // 006ED3F6 mov [esp+0x2C], eax
    c.eax = c.esp + 0x2Cu;  // 006ED3FA lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006ED3FE push eax
    Push(c, c.ecx);  // 006ED3FF push ecx
    c.eax = c.esp;  // 006ED400 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006ED402 mov [esp+0x50], esp
    Push(c, 0x6D6750u);  // 006ED406 push 0x6D6750
    Push(c, 0x0u);  // 006ED40B push 0x00
    Push(c, 0x0u);  // 006ED40D push 0x00
    Push(c, 0x0u);  // 006ED40F push 0x00
    Push(c, 0x0u);  // 006ED411 push 0x00
    W32(c.esp + 0x4Cu, c.ecx);  // 006ED413 mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 006ED417 mov [esp+0x50], edx
    W32(c.eax, c.ebx);  // 006ED41B mov [eax], ebx
    CallAt(c, 0x0045A540, 0x006ED422);  // 006ED41D call 0x0045A540
    Push(c, 0x3E800000u);  // 006ED422 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x006ED42D);  // 006ED427 call [0x00922230]
    FstpF(c, c.esp + 0x1Cu);  // 006ED42D fstp [esp+0x1C]
    c.esp = c.esp + 0x1Cu;  // 006ED431 add esp, 0x1C
    CallAt(c, 0x0011E4F0, 0x006ED439);  // 006ED434 call 0x0011E4F0
    Push(c, 0x5u);  // 006ED439 push 0x05
    c.esi = c.esi + 1u;  // 006ED43B inc esi
    CallAt(c, R32(0x92222Cu), 0x006ED442);  // 006ED43C call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 006ED442 add eax, 0x03
    c.ecx = 0u;  // 006ED445 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 006ED447 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006ED44C setl cl
    c.eax = c.ecx;  // 006ED44F mov eax, ecx
    if (c.eax != 0) goto loc_006ED390;  // 006ED453 jnz 0x006ED390
    c.esi = 0u;  // 006ED459 xor esi, esi
loc_006ED45B:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Cu)));  // 006ED45B mov al, byte ptr [esp+0x4C]
    if ((c.eax & 0xFF) != 0) {  // 006ED461 jz 0x006ED4AD
        c.edx = c.esp + 0x20u;  // 006ED463 lea edx, [esp+0x20]
        Push(c, c.ebx);  // 006ED467 push ebx
        Push(c, c.edx);  // 006ED468 push edx
        CallAt(c, R32(0x922B20u), 0x006ED46F);  // 006ED469 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006ED46F mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 006ED471 mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 006ED475 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 006ED478 mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 006ED47C mov eax, [eax+0x08]
        Push(c, c.ebx);  // 006ED47F push ebx
        W32(c.esp + 0x40u, c.eax);  // 006ED480 mov [esp+0x40], eax
        CallAt(c, R32(0x922B90u), 0x006ED48A);  // 006ED484 call [0x00922B90]
        c.eax = c.eax + 0x32u;  // 006ED48A add eax, 0x32
        W32(c.esp + 0x54u, c.eax);  // 006ED48D mov [esp+0x54], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006ED491 fild [esp+0x54]
        c.ecx = c.esp + 0x38u;  // 006ED495 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 006ED499 push ecx
        FstpF(c, c.esp + 0x58u);  // 006ED49A fstp [esp+0x58]
        c.edx = R32(c.esp + 0x58u);  // 006ED49E mov edx, [esp+0x58]
        Push(c, c.edx);  // 006ED4A2 push edx
        Push(c, c.ebx);  // 006ED4A3 push ebx
        CallAt(c, R32(0x922558u), 0x006ED4AA);  // 006ED4A4 call [0x00922558]
        c.esp = c.esp + 0x18u;  // 006ED4AA add esp, 0x18
    }
    ua = c.edi; ub = c.esi;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006ED4AF mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua == ub) goto loc_006ED4DD;  // 006ED4B7 jz 0x006ED4DD
    c.eax = R32(c.esp + 0x1Cu);  // 006ED4B9 mov eax, [esp+0x1C]
    c.ebx = c.edi + c.eax * 4;  // 006ED4BD lea ebx, [edi+eax*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 006ED4C2 mov esi, edi
    if (ua == ub) goto loc_006ED4D4;  // 006ED4C4 jz 0x006ED4D4
loc_006ED4C6:
    c.ecx = c.esi;  // 006ED4C6 mov ecx, esi
    CallAt(c, 0x0011D640, 0x006ED4CD);  // 006ED4C8 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 006ED4CD add esi, 0x04
    if (c.esi != c.ebx) goto loc_006ED4C6;  // 006ED4D2 jnz 0x006ED4C6
loc_006ED4D4:
    Push(c, c.edi);  // 006ED4D4 push edi
    CallAt(c, 0x002F5E10, 0x006ED4DA);  // 006ED4D5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006ED4DA add esp, 0x04
loc_006ED4DD:
    c.ecx = R32(c.esp + 0x38u);  // 006ED4DD mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006ED4E1 pop edi
    c.esi = Pop(c);  // 006ED4E2 pop esi
    c.ebp = Pop(c);  // 006ED4E3 pop ebp
    W32(c.fs_base, c.ecx);  // 006ED4E4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006ED4EB pop ebx
    c.esp = c.esp + 0x34u;  // 006ED4EC add esp, 0x34
    return Ret(c);  // 006ED4EF ret
}

// BroLvl_mons1_Event11HedgerowBlast (006FF5D0): calls Scr_GetEntArray ("event11_explodingHedge"), the script interface's GScr_GetEntArray ("event11_hedgerowBerm"), DynArray_Resize (2 times), the script interface's GScr_Delete, the script interface's GScr_ConnectPaths, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("event11_field_fire"), StringMap_Index_PROLOGUE_461120 ("fire_field", "hedgerow_exp"), the script interface's GScr_GetEntArray ("event11_hedgerowBlast"), Scr_StartThread_ent_f_f_f_f_f_f_hash_PROLOGUE, Scr_Wait, DynArray_Resize (2 times), the script interface's GScr_Delete, the script interface's GScr_ConnectPaths, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("event11_field_fire"), the script interface's GScr_PlaySound ("fire_field"), Scr_Free; sets to 1 the byte +0x50 of an object it holds (the level object for a notify); threads of BroScr_ShellIncomingThenImpact; in an SEH frame, its script strings released
void BroLvl_mons1_Event11HedgerowBlast(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FF5D0 push 0xFFFFFFFF
    Push(c, 0x362374u);  // 006FF5D2 push 0x362374
    c.eax = R32(c.fs_base);  // 006FF5D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FF5DD push eax
    W32(c.fs_base, c.esp);  // 006FF5DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006FF5E5 sub esp, 0x28
    Push(c, c.ebx);  // 006FF5E8 push ebx
    Push(c, c.ebp);  // 006FF5E9 push ebp
    c.ebp = 0u;  // 006FF5EA xor ebp, ebp
    Push(c, c.esi);  // 006FF5EC push esi
    Push(c, c.edi);  // 006FF5ED push edi
    W32(c.esp + 0x2Cu, c.ebp);  // 006FF5EE mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 006FF5F2 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 006FF5F6 mov [esp+0x34], ebp
    Push(c, 0x81BEE0u);  // 006FF5FA push 0x81BEE0
    c.ecx = c.esp + 0x14u;  // 006FF5FF lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 006FF603 mov [esp+0x44], ebp
    CallAt(c, 0x0011EB50, 0x006FF60C);  // 006FF607 call 0x0011EB50
    Push(c, c.ebp);  // 006FF60C push ebp
    c.ecx = c.esp + 0x30u;  // 006FF60D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006FF611 push ecx
    c.eax = 0xD786B4Cu;  // 006FF612 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006FF617 push eax
    c.edx = c.esp + 0x1Cu;  // 006FF618 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006FF61C push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006FF61D mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011F5D0, 0x006FF627);  // 006FF622 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006FF627 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006FF62A lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006FF62E mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x006FF638);  // 006FF633 call 0x0011D640
    Push(c, 0x81BEC8u);  // 006FF638 push 0x81BEC8
    c.ecx = c.esp + 0x14u;  // 006FF63D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FF646);  // 006FF641 call 0x0011EB50
    Push(c, c.ebp);  // 006FF646 push ebp
    Push(c, c.ebp);  // 006FF647 push ebp
    Push(c, c.ebp);  // 006FF648 push ebp
    c.eax = c.esp + 0x1Cu;  // 006FF649 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006FF64D push 0xD786B4C
    Push(c, c.eax);  // 006FF652 push eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006FF653 mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x006FF65E);  // 006FF658 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006FF65E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006FF661 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006FF665 mov ebx, eax
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006FF667 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x006FF671);  // 006FF66C call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x48u)));  // 006FF671 mov al, byte ptr [esp+0x48]
    if ((c.eax & 0xFF) == 0) goto loc_006FF775;  // 006FF677 jz 0x006FF775
    c.ecx = R32(c.esp + 0x34u);  // 006FF67D mov ecx, [esp+0x34]
    c.eax = 0u;  // 006FF681 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006FF685 setnle al
    if (c.eax == c.ebp) goto loc_006FF713;  // 006FF68A jz 0x006FF713
    c.edi = 0u;  // 006FF690 xor edi, edi
    c.esi = 0x1u;  // 006FF692 mov esi, 0x01
loc_006FF697:
    c.ebp = c.esi - 0x1u;  // 006FF697 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006FF69C jnb 0x006FF6A7
        c.ecx = R32(c.esp + 0x2Cu);  // 006FF69E mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 006FF6A2 lea eax, [edi+ecx*1]
        goto loc_006FF6BB;  // 006FF6A5 jmp 0x006FF6BB
    }
    c.edx = c.esi + 0x3u;  // 006FF6A7 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006FF6AA push edx
    Push(c, c.esi);  // 006FF6AB push esi
    c.ecx = c.esp + 0x34u;  // 006FF6AC lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006FF6B5);  // 006FF6B0 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 006FF6B5 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 006FF6B9 add eax, edi
loc_006FF6BB:
    c.ecx = R32(c.eax);  // 006FF6BB mov ecx, [eax]
    Push(c, c.ecx);  // 006FF6BD push ecx
    CallAt(c, R32(0x922214u), 0x006FF6C4);  // 006FF6BE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006FF6C4 add esp, 0x04
    if (c.eax == 0) goto loc_006FF6FB;  // 006FF6C9 jz 0x006FF6FB
    if (c.ebp < R32(c.esp + 0x34u)) {  // 006FF6CF jnb 0x006FF6DA
        c.edx = R32(c.esp + 0x2Cu);  // 006FF6D1 mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 006FF6D5 lea eax, [edi+edx*1]
        goto loc_006FF6EF;  // 006FF6D8 jmp 0x006FF6EF
    }
    c.eax = c.esi + 0x3u;  // 006FF6DA lea eax, [esi+0x03]
    Push(c, c.eax);  // 006FF6DD push eax
    Push(c, c.esi);  // 006FF6DE push esi
    c.ecx = c.esp + 0x34u;  // 006FF6DF lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006FF6E8);  // 006FF6E3 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 006FF6E8 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 006FF6EC lea eax, [edi+ecx*1]
loc_006FF6EF:
    c.eax = R32(c.eax);  // 006FF6EF mov eax, [eax]
    Push(c, c.eax);  // 006FF6F1 push eax
    CallAt(c, R32(0x922540u), 0x006FF6F8);  // 006FF6F2 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006FF6F8 add esp, 0x04
loc_006FF6FB:
    c.ecx = R32(c.esp + 0x34u);  // 006FF6FB mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 006FF6FF inc esi
    c.eax = 0u;  // 006FF700 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006FF702 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006FF705 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006FF70A setl al
    if (c.eax != 0) goto loc_006FF697;  // 006FF70F jnz 0x006FF697
    c.ebp = 0u;  // 006FF711 xor ebp, ebp
loc_006FF713:
    Push(c, c.ebx);  // 006FF713 push ebx
    CallAt(c, R32(0x922574u), 0x006FF71A);  // 006FF714 call [0x00922574]
    Push(c, c.ebx);  // 006FF71A push ebx
    CallAt(c, R32(0x922540u), 0x006FF721);  // 006FF71B call [0x00922540]
    c.esp = c.esp + 0x8u;  // 006FF721 add esp, 0x08
    Push(c, 0x81BEB4u);  // 006FF724 push 0x81BEB4
    c.ecx = c.esp + 0x4Cu;  // 006FF729 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x006FF732);  // 006FF72D call 0x0011EB50
    Push(c, c.ebp);  // 006FF732 push ebp
    Push(c, c.ebp);  // 006FF733 push ebp
    Push(c, c.ebp);  // 006FF734 push ebp
    c.eax = c.esp + 0x54u;  // 006FF735 lea eax, [esp+0x54]
    Push(c, 0xD786B4Cu);  // 006FF739 push 0xD786B4C
    Push(c, c.eax);  // 006FF73E push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006FF73F mov byte ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x006FF74A);  // 006FF744 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006FF74A add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 006FF74D lea ecx, [esp+0x48]
    c.esi = c.eax;  // 006FF751 mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006FF753 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x006FF75D);  // 006FF758 call 0x0011D640
    Push(c, 0x81BEA8u);  // 006FF75D push 0x81BEA8
    c.ecx = c.esp + 0x4Cu;  // 006FF762 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x006FF76B);  // 006FF766 call 0x0011EB50
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006FF76B mov byte ptr [esp+0x40], 0x04
    goto loc_006FF971;  // 006FF770 jmp 0x006FF971
loc_006FF775:
    c.ecx = R32(0x921FDCu);  // 006FF775 mov ecx, [0x00921FDC]
    Push(c, 0x81BE98u);  // 006FF77B push 0x81BE98
    c.edx = c.esp + 0x4Cu;  // 006FF780 lea edx, [esp+0x4C]
    c.edi = 0x8E4346CEu;  // 006FF784 mov edi, 0x8E4346CE
    Push(c, c.edx);  // 006FF789 push edx
    c.ecx = c.ecx + 0x488u;  // 006FF78A add ecx, 0x488
    W32(c.esp + 0x50u, c.edi);  // 006FF790 mov [esp+0x50], edi
    CallAt(c, 0x00461120, 0x006FF799);  // 006FF794 call 0x00461120
    c.ecx = c.eax;  // 006FF799 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006FF7A0);  // 006FF79B call 0x0011DD20
    Push(c, 0x81BE80u);  // 006FF7A0 push 0x81BE80
    c.ecx = c.esp + 0x4Cu;  // 006FF7A5 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x006FF7AE);  // 006FF7A9 call 0x0011EB50
    Push(c, c.ebp);  // 006FF7AE push ebp
    Push(c, c.ebp);  // 006FF7AF push ebp
    Push(c, c.ebp);  // 006FF7B0 push ebp
    c.eax = c.esp + 0x54u;  // 006FF7B1 lea eax, [esp+0x54]
    Push(c, 0xD786B4Cu);  // 006FF7B5 push 0xD786B4C
    Push(c, c.eax);  // 006FF7BA push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 006FF7BB mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221C4u), 0x006FF7C6);  // 006FF7C0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006FF7C6 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 006FF7C9 lea ecx, [esp+0x48]
    c.esi = c.eax;  // 006FF7CD mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006FF7CF mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x006FF7D9);  // 006FF7D4 call 0x0011D640
    LoadSS(c, 0, R32(0x81BE7Cu));  // 006FF7D9 movss xmm0, dword ptr [0x0081BE7C]
    c.ecx = c.esp + 0x48u;  // 006FF7E1 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006FF7E5 push ecx
    c.edx = c.esp + 0x14u;  // 006FF7E6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006FF7EA push edx
    c.eax = c.esp + 0x1Cu;  // 006FF7EB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006FF7EF push eax
    c.ecx = c.esp + 0x24u;  // 006FF7F0 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006FF7F4 push ecx
    c.edx = c.esp + 0x2Cu;  // 006FF7F5 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006FF7F9 push edx
    c.eax = c.esp + 0x34u;  // 006FF7FA lea eax, [esp+0x34]
    Push(c, c.eax);  // 006FF7FE push eax
    c.ecx = c.esp + 0x3Cu;  // 006FF7FF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006FF803 push ecx
    Push(c, c.ecx);  // 006FF804 push ecx
    c.eax = c.esp;  // 006FF805 mov eax, esp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FF807 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 006FF80D movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x48u, c.esp);  // 006FF815 mov [esp+0x48], esp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006FF819 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7C6490u));  // 006FF81F movss xmm0, dword ptr [0x007C6490]
    Push(c, 0x1705A0u);  // 006FF827 push 0x1705A0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006FF82C movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 006FF832 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebp);  // 006FF83A push ebp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006FF83B movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 006FF841 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebp);  // 006FF849 push ebp
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006FF84A movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 006FF850 movss xmm0, dword ptr [0x0083EBC4]
    Push(c, c.ebp);  // 006FF858 push ebp
    Push(c, c.ebp);  // 006FF859 push ebp
    W32(c.esp + 0x7Cu, c.edi);  // 006FF85A mov [esp+0x7C], edi
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 006FF85E movss [esp+0x58], xmm0
    W32(c.eax, c.esi);  // 006FF864 mov [eax], esi
    CallAt(c, 0x0045AE40, 0x006FF86B);  // 006FF866 call 0x0045AE40
    Push(c, 0x3FCCCCCDu);  // 006FF86B push 0x3FCCCCCD
    CallAt(c, 0x0011E4F0, 0x006FF875);  // 006FF870 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x6Cu);  // 006FF875 mov ecx, [esp+0x6C]
    c.eax = 0u;  // 006FF879 xor eax, eax
    c.esp = c.esp + 0x38u;  // 006FF87B add esp, 0x38
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006FF880 setnle al
    if (c.eax == c.ebp) goto loc_006FF925;  // 006FF885 jz 0x006FF925
    c.edi = 0u;  // 006FF88B xor edi, edi
    c.esi = 0x1u;  // 006FF88D mov esi, 0x01
loc_006FF892:
    c.ebp = c.esi - 0x1u;  // 006FF892 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006FF897 jnb 0x006FF8A2
        c.edx = R32(c.esp + 0x2Cu);  // 006FF899 mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 006FF89D lea eax, [edi+edx*1]
        goto loc_006FF8B7;  // 006FF8A0 jmp 0x006FF8B7
    }
    c.eax = c.esi + 0x3u;  // 006FF8A2 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006FF8A5 push eax
    Push(c, c.esi);  // 006FF8A6 push esi
    c.ecx = c.esp + 0x34u;  // 006FF8A7 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006FF8B0);  // 006FF8AB call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 006FF8B0 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 006FF8B4 lea eax, [edi+ecx*1]
loc_006FF8B7:
    c.edx = R32(c.eax);  // 006FF8B7 mov edx, [eax]
    Push(c, c.edx);  // 006FF8B9 push edx
    CallAt(c, R32(0x922214u), 0x006FF8C0);  // 006FF8BA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006FF8C0 add esp, 0x04
    if (c.eax == 0) goto loc_006FF8F6;  // 006FF8C5 jz 0x006FF8F6
    if (c.ebp < R32(c.esp + 0x34u)) {  // 006FF8CB jnb 0x006FF8D5
        c.eax = R32(c.esp + 0x2Cu);  // 006FF8CD mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 006FF8D1 add eax, edi
        goto loc_006FF8EA;  // 006FF8D3 jmp 0x006FF8EA
    }
    c.ecx = c.esi + 0x3u;  // 006FF8D5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006FF8D8 push ecx
    Push(c, c.esi);  // 006FF8D9 push esi
    c.ecx = c.esp + 0x34u;  // 006FF8DA lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006FF8E3);  // 006FF8DE call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006FF8E3 mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 006FF8E7 lea eax, [edi+edx*1]
loc_006FF8EA:
    c.eax = R32(c.eax);  // 006FF8EA mov eax, [eax]
    Push(c, c.eax);  // 006FF8EC push eax
    CallAt(c, R32(0x922540u), 0x006FF8F3);  // 006FF8ED call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006FF8F3 add esp, 0x04
loc_006FF8F6:
    Push(c, c.ebx);  // 006FF8F6 push ebx
    CallAt(c, R32(0x922574u), 0x006FF8FD);  // 006FF8F7 call [0x00922574]
    Push(c, c.ebx);  // 006FF8FD push ebx
    CallAt(c, R32(0x922540u), 0x006FF904);  // 006FF8FE call [0x00922540]
    c.ecx = R32(c.esp + 0x3Cu);  // 006FF904 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 006FF908 add esp, 0x08
    c.esi = c.esi + 1u;  // 006FF90B inc esi
    c.edx = 0u;  // 006FF90C xor edx, edx
    c.eax = c.esi - 0x1u;  // 006FF90E lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006FF911 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006FF916 setl dl
    c.eax = c.edx;  // 006FF919 mov eax, edx
    if (c.eax != 0) goto loc_006FF892;  // 006FF91D jnz 0x006FF892
    c.ebp = 0u;  // 006FF923 xor ebp, ebp
loc_006FF925:
    Push(c, 0x81BEB4u);  // 006FF925 push 0x81BEB4
    c.ecx = c.esp + 0x4Cu;  // 006FF92A lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x006FF933);  // 006FF92E call 0x0011EB50
    Push(c, c.ebp);  // 006FF933 push ebp
    Push(c, c.ebp);  // 006FF934 push ebp
    Push(c, c.ebp);  // 006FF935 push ebp
    c.eax = c.esp + 0x54u;  // 006FF936 lea eax, [esp+0x54]
    Push(c, 0xD786B4Cu);  // 006FF93A push 0xD786B4C
    Push(c, c.eax);  // 006FF93F push eax
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 006FF940 mov byte ptr [esp+0x54], 0x06
    CallAt(c, R32(0x9221C4u), 0x006FF94B);  // 006FF945 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006FF94B add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 006FF94E lea ecx, [esp+0x48]
    c.esi = c.eax;  // 006FF952 mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006FF954 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x006FF95E);  // 006FF959 call 0x0011D640
    Push(c, 0x81BEA8u);  // 006FF95E push 0x81BEA8
    c.ecx = c.esp + 0x4Cu;  // 006FF963 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x006FF96C);  // 006FF967 call 0x0011EB50
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 006FF96C mov byte ptr [esp+0x40], 0x07
loc_006FF971:
    Push(c, c.ebp);  // 006FF971 push ebp
    Push(c, c.ebp);  // 006FF972 push ebp
    c.ecx = c.esp + 0x50u;  // 006FF973 lea ecx, [esp+0x50]
    Push(c, c.ebp);  // 006FF977 push ebp
    Push(c, c.ecx);  // 006FF978 push ecx
    Push(c, c.esi);  // 006FF979 push esi
    CallAt(c, R32(0x9221DCu), 0x006FF980);  // 006FF97A call [0x009221DC]
    c.ecx = c.esp + 0x5Cu;  // 006FF980 lea ecx, [esp+0x5C]
    c.esp = c.esp + 0x14u;  // 006FF984 add esp, 0x14
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006FF987 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x006FF991);  // 006FF98C call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 006FF991 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006FF997 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 006FF99F jz 0x006FF9AA
        Push(c, c.eax);  // 006FF9A1 push eax
        CallAt(c, 0x002F5E10, 0x006FF9A7);  // 006FF9A2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006FF9A7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 006FF9AA mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006FF9AE pop edi
    c.esi = Pop(c);  // 006FF9AF pop esi
    c.ebp = Pop(c);  // 006FF9B0 pop ebp
    W32(c.fs_base, c.ecx);  // 006FF9B1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FF9B8 pop ebx
    c.esp = c.esp + 0x34u;  // 006FF9B9 add esp, 0x34
    return Ret(c);  // 006FF9BC ret
}

// BroLvl_mons1_ScrIface_Alloc_CreateThread_event11_hill_warpToSpot (00705CD0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event11_hill_warpToSpot"), the script interface's ScrEnt_GetOrigin, Scr_Wait, BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's Player_Call24EBF0, Scr_WaitOnObject (4 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_mons1_NotifyObjectivesComplete, PtrArray_RemoveValue, the script interface's GScr_Delete, BroLvl_mons1_CheckpointRailWeapons, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x0C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_ScrIface_Alloc_CreateThread_event11_hill_warpToSpot(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00705CD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00705CD6 push 0xFFFFFFFF
    Push(c, 0x362724u);  // 00705CD8 push 0x362724
    Push(c, c.eax);  // 00705CDD push eax
    c.eax = R32(0x921FDCu);  // 00705CDE mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 00705CE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00705CEA sub esp, 0x1C
    ua = c.eax;
    Push(c, c.ebx);  // 00705CEF push ebx
    Push(c, c.ebp);  // 00705CF0 push ebp
    Push(c, c.esi);  // 00705CF1 push esi
    Push(c, c.edi);  // 00705CF2 push edi
    if (ua != 0) {  // 00705CF3 jz 0x00705CFA
        c.eax = c.eax + 0x4u;  // 00705CF5 add eax, 0x04
        goto loc_00705CFC;  // 00705CF8 jmp 0x00705CFC
    }
    c.eax = 0u;  // 00705CFA xor eax, eax
loc_00705CFC:
    c.esi = R32(c.eax);  // 00705CFC mov esi, [eax]
    Push(c, 0x10u);  // 00705CFE push 0x10
    CallAt(c, R32(0x922928u), 0x00705D06);  // 00705D00 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00705D06 add esp, 0x04
    if (c.eax != 0) {  // 00705D0B jz 0x00705D26
        W32(c.eax, 0x7F4A1Cu);  // 00705D0D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6FA2B0u);  // 00705D13 mov dword ptr [eax+0x04], 0x6FA2B0
        W32(c.eax + 0x8u, c.esi);  // 00705D1A mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 00705D1D mov dword ptr [eax+0x0C], 0x03
        goto loc_00705D28;  // 00705D24 jmp 0x00705D28
    }
    c.eax = 0u;  // 00705D26 xor eax, eax
loc_00705D28:
    Push(c, 0x0u);  // 00705D28 push 0x00
    Push(c, c.eax);  // 00705D2A push eax
    Push(c, c.esi);  // 00705D2B push esi
    Push(c, 0x0u);  // 00705D2C push 0x00
    Push(c, 0x0u);  // 00705D2E push 0x00
    Push(c, 0x0u);  // 00705D30 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00705D38);  // 00705D32 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00705D38 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00705D3D add esp, 0x18
    if (c.eax != 0) {  // 00705D42 jz 0x00705D49
        c.eax = c.eax + 0x4u;  // 00705D44 add eax, 0x04
        goto loc_00705D4B;  // 00705D47 jmp 0x00705D4B
    }
    c.eax = 0u;  // 00705D49 xor eax, eax
loc_00705D4B:
    c.esi = R32(c.eax);  // 00705D4B mov esi, [eax]
    Push(c, 0xCu);  // 00705D4D push 0x0C
    CallAt(c, R32(0x922928u), 0x00705D55);  // 00705D4F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00705D55 add esp, 0x04
    if (c.eax != 0) {  // 00705D5A jz 0x00705D6E
        W32(c.eax, 0x7F5BA0u);  // 00705D5C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E1790u);  // 00705D62 mov dword ptr [eax+0x04], 0x6E1790
        W32(c.eax + 0x8u, c.esi);  // 00705D69 mov [eax+0x08], esi
        goto loc_00705D70;  // 00705D6C jmp 0x00705D70
    }
    c.eax = 0u;  // 00705D6E xor eax, eax
loc_00705D70:
    Push(c, 0x0u);  // 00705D70 push 0x00
    Push(c, c.eax);  // 00705D72 push eax
    Push(c, c.esi);  // 00705D73 push esi
    Push(c, 0x0u);  // 00705D74 push 0x00
    Push(c, 0x0u);  // 00705D76 push 0x00
    Push(c, 0x0u);  // 00705D78 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00705D80);  // 00705D7A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00705D80 add esp, 0x18
    Push(c, 0x81C2F4u);  // 00705D83 push 0x81C2F4
    c.ecx = c.esp + 0x14u;  // 00705D88 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00705D91);  // 00705D8C call 0x0011EB50
    Push(c, 0x0u);  // 00705D91 push 0x00
    Push(c, 0x0u);  // 00705D93 push 0x00
    Push(c, 0x0u);  // 00705D95 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00705D97 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00705D9B push 0xD786B4C
    Push(c, c.eax);  // 00705DA0 push eax
    W32(c.esp + 0x48u, 0x0u);  // 00705DA1 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221C4u), 0x00705DAF);  // 00705DA9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00705DAF add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00705DB2 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00705DB6 mov esi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00705DB8 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00705DC5);  // 00705DC0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00705DC5 lea ecx, [esp+0x14]
    Push(c, c.esi);  // 00705DC9 push esi
    Push(c, c.ecx);  // 00705DCA push ecx
    CallAt(c, R32(0x922B20u), 0x00705DD1);  // 00705DCB call [0x00922B20]
    c.edi = R32(c.eax);  // 00705DD1 mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00705DD3 mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 00705DD6 mov ebp, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 00705DD9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83ECD8u));  // 00705DDC movss xmm1, dword ptr [0x0083ECD8]
    Push(c, 0x3F800000u);  // 00705DE4 push 0x3F800000
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00705DE9 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00705DEF movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00705DF5 movss [esp+0x28], xmm0
    CallAt(c, 0x0011E4F0, 0x00705E00);  // 00705DFB call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 00705E00 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00705E04 add esp, 0x08
    c.eax = c.esp;  // 00705E07 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00705E09 mov [esp+0x14], esp
    W8(c.eax, uint8_t(0x0u));  // 00705E0D mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x18u);  // 00705E10 mov eax, [esp+0x18]
    c.esp = c.esp - 0xCu;  // 00705E14 sub esp, 0x0C
    c.edx = c.esp;  // 00705E17 mov edx, esp
    W32(c.edx, c.eax);  // 00705E19 mov [edx], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00705E1B mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 00705E1F mov [edx+0x04], ecx
    c.esp = c.esp - 0xCu;  // 00705E22 sub esp, 0x0C
    W32(c.edx + 0x8u, c.eax);  // 00705E25 mov [edx+0x08], eax
    c.ecx = c.esp;  // 00705E28 mov ecx, esp
    W32(c.ecx, c.edi);  // 00705E2A mov [ecx], edi
    W32(c.ecx + 0x4u, c.ebx);  // 00705E2C mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebp);  // 00705E2F mov [ecx+0x08], ebp
    CallAt(c, 0x006EF020, 0x00705E37);  // 00705E32 call 0x006EF020
    c.edx = c.esp + 0x3Cu;  // 00705E37 lea edx, [esp+0x3C]
    Push(c, c.esi);  // 00705E3B push esi
    Push(c, c.edx);  // 00705E3C push edx
    CallAt(c, R32(0x922BA0u), 0x00705E43);  // 00705E3D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00705E43 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00705E45 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00705E49 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00705E4C mov [esp+0x3C], edx
    c.edx = R32(0x921FFCu);  // 00705E50 mov edx, [0x00921FFC]
    c.eax = R32(c.eax + 0x8u);  // 00705E56 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00705E59 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00705E5D push ecx
    Push(c, c.edx);  // 00705E5E push edx
    W32(c.esp + 0x48u, c.eax);  // 00705E5F mov [esp+0x48], eax
    CallAt(c, R32(0x9227FCu), 0x00705E69);  // 00705E63 call [0x009227FC]
    c.eax = R32(0x921FDCu);  // 00705E69 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x8A8u);  // 00705E6E mov ecx, [eax+0x8A8]
    Push(c, c.ecx);  // 00705E74 push ecx
    CallAt(c, 0x0011E780, 0x00705E7A);  // 00705E75 call 0x0011E780
    c.edx = R32(0x921FDCu);  // 00705E7A mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA2Cu);  // 00705E80 mov eax, [edx+0xA2C]
    Push(c, c.eax);  // 00705E86 push eax
    CallAt(c, 0x0011E780, 0x00705E8C);  // 00705E87 call 0x0011E780
    c.ecx = R32(0x921FDCu);  // 00705E8C mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9C0u);  // 00705E92 mov edx, [ecx+0x9C0]
    Push(c, c.edx);  // 00705E98 push edx
    CallAt(c, 0x0011E780, 0x00705E9E);  // 00705E99 call 0x0011E780
    c.eax = R32(0x921FDCu);  // 00705E9E mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x908u);  // 00705EA3 mov ecx, [eax+0x908]
    Push(c, c.ecx);  // 00705EA9 push ecx
    CallAt(c, 0x0011E780, 0x00705EAF);  // 00705EAA call 0x0011E780
    c.eax = R32(0x921FDCu);  // 00705EAF mov eax, [0x00921FDC]
    c.esp = c.esp + 0x3Cu;  // 00705EB4 add esp, 0x3C
    if (c.eax != 0) {  // 00705EB9 jz 0x00705EC0
        c.eax = c.eax + 0x4u;  // 00705EBB add eax, 0x04
        goto loc_00705EC2;  // 00705EBE jmp 0x00705EC2
    }
    c.eax = 0u;  // 00705EC0 xor eax, eax
loc_00705EC2:
    c.esi = R32(c.eax);  // 00705EC2 mov esi, [eax]
    Push(c, 0xCu);  // 00705EC4 push 0x0C
    CallAt(c, R32(0x922928u), 0x00705ECC);  // 00705EC6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00705ECC add esp, 0x04
    if (c.eax != 0) {  // 00705ED1 jz 0x00705EE5
        W32(c.eax, 0x7F5BA0u);  // 00705ED3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEE10u);  // 00705ED9 mov dword ptr [eax+0x04], 0x6EEE10
        W32(c.eax + 0x8u, c.esi);  // 00705EE0 mov [eax+0x08], esi
        goto loc_00705EE7;  // 00705EE3 jmp 0x00705EE7
    }
    c.eax = 0u;  // 00705EE5 xor eax, eax
loc_00705EE7:
    Push(c, 0x0u);  // 00705EE7 push 0x00
    Push(c, c.eax);  // 00705EE9 push eax
    Push(c, c.esi);  // 00705EEA push esi
    Push(c, 0x0u);  // 00705EEB push 0x00
    Push(c, 0x0u);  // 00705EED push 0x00
    Push(c, 0x0u);  // 00705EEF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00705EF7);  // 00705EF1 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00705EF7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00705EFC add esp, 0x18
    if (c.eax != 0) {  // 00705F01 jz 0x00705F08
        c.eax = c.eax + 0x4u;  // 00705F03 add eax, 0x04
        goto loc_00705F0A;  // 00705F06 jmp 0x00705F0A
    }
    c.eax = 0u;  // 00705F08 xor eax, eax
loc_00705F0A:
    c.esi = R32(c.eax);  // 00705F0A mov esi, [eax]
    Push(c, 0xCu);  // 00705F0C push 0x0C
    CallAt(c, R32(0x922928u), 0x00705F14);  // 00705F0E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00705F14 add esp, 0x04
    if (c.eax != 0) {  // 00705F19 jz 0x00705F2D
        W32(c.eax, 0x7F5BA0u);  // 00705F1B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEF00u);  // 00705F21 mov dword ptr [eax+0x04], 0x6EEF00
        W32(c.eax + 0x8u, c.esi);  // 00705F28 mov [eax+0x08], esi
        goto loc_00705F2F;  // 00705F2B jmp 0x00705F2F
    }
    c.eax = 0u;  // 00705F2D xor eax, eax
loc_00705F2F:
    Push(c, 0x0u);  // 00705F2F push 0x00
    Push(c, c.eax);  // 00705F31 push eax
    Push(c, c.esi);  // 00705F32 push esi
    Push(c, 0x0u);  // 00705F33 push 0x00
    Push(c, 0x0u);  // 00705F35 push 0x00
    Push(c, 0x0u);  // 00705F37 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00705F3F);  // 00705F39 call [0x0092216C]
    c.eax = 0xAu;  // 00705F3F mov eax, 0x0A
    Push(c, c.eax);  // 00705F44 push eax
    CallAt(c, 0x006DA9D0, 0x00705F4A);  // 00705F45 call 0x006DA9D0
    c.edx = R32(0x921FDCu);  // 00705F4A mov edx, [0x00921FDC]
    c.ecx = R32(c.edx + 0xA78u);  // 00705F50 mov ecx, [edx+0xA78]
    c.esp = c.esp + 0x18u;  // 00705F56 add esp, 0x18
    c.eax = c.esp;  // 00705F59 mov eax, esp
    W32(c.eax, c.ecx);  // 00705F5B mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00705F5D mov edx, [0x00921FDC]
    c.edx = c.edx + 0xA64u;  // 00705F63 add edx, 0xA64
    W32(c.esp + 0x14u, c.esp);  // 00705F69 mov [esp+0x14], esp
    Push(c, c.edx);  // 00705F6D push edx
    CallAt(c, 0x0019BA60, 0x00705F73);  // 00705F6E call 0x0019BA60
    c.eax = R32(0x921FDCu);  // 00705F73 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA78u);  // 00705F78 mov ecx, [eax+0xA78]
    Push(c, c.ecx);  // 00705F7E push ecx
    CallAt(c, R32(0x922540u), 0x00705F85);  // 00705F7F call [0x00922540]
    c.esp = c.esp + 0xCu;  // 00705F85 add esp, 0x0C
    CallAt(c, 0x006D6840, 0x00705F8D);  // 00705F88 call 0x006D6840
    c.eax = R32(0x921FDCu);  // 00705F8D mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00705F94 jz 0x00705F9B
        c.eax = c.eax + 0x4u;  // 00705F96 add eax, 0x04
        goto loc_00705F9D;  // 00705F99 jmp 0x00705F9D
    }
    c.eax = 0u;  // 00705F9B xor eax, eax
loc_00705F9D:
    c.esi = R32(c.eax);  // 00705F9D mov esi, [eax]
    Push(c, 0x10u);  // 00705F9F push 0x10
    CallAt(c, R32(0x922928u), 0x00705FA7);  // 00705FA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00705FA7 add esp, 0x04
    if (c.eax != 0) {  // 00705FAC jz 0x00705FC4
        W32(c.eax, 0x7F4ADCu);  // 00705FAE mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x704160u);  // 00705FB4 mov dword ptr [eax+0x04], 0x704160
        W32(c.eax + 0x8u, c.esi);  // 00705FBB mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00705FBE mov byte ptr [eax+0x0C], 0x01
        goto loc_00705FC6;  // 00705FC2 jmp 0x00705FC6
    }
    c.eax = 0u;  // 00705FC4 xor eax, eax
loc_00705FC6:
    Push(c, 0x0u);  // 00705FC6 push 0x00
    Push(c, c.eax);  // 00705FC8 push eax
    Push(c, c.esi);  // 00705FC9 push esi
    Push(c, 0x0u);  // 00705FCA push 0x00
    Push(c, 0x0u);  // 00705FCC push 0x00
    Push(c, 0x0u);  // 00705FCE push 0x00
    CallAt(c, R32(0x92216Cu), 0x00705FD6);  // 00705FD0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x44u);  // 00705FD6 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00705FDA add esp, 0x18
    c.edi = Pop(c);  // 00705FDD pop edi
    c.esi = Pop(c);  // 00705FDE pop esi
    c.ebp = Pop(c);  // 00705FDF pop ebp
    W32(c.fs_base, c.ecx);  // 00705FE0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00705FE7 pop ebx
    c.esp = c.esp + 0x28u;  // 00705FE8 add esp, 0x28
    return Ret(c);  // 00705FEB ret
}

// BroLvl_mons1_EndOn_GetOrigin_script_model (00719570): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("c_1stInffall_Multi_4M"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_UseAnimTree ("mons1_jeep_drivergunner_dummies"), the script interface's ScrEnt_SetAnimname ("driver"), the script interface's ScrEnt_SetTargetname ("fake_dead_driver"), the script interface's GScr_GetTagOrigin ("tag_driver"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetTagAngles ("tag_driver"), the script interface's ScrEnt_SetAngles, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_mons1_EndOn_GetOrigin_script_model(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00719570 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00719576 push 0xFFFFFFFF
    Push(c, 0x3634C8u);  // 00719578 push 0x3634C8
    Push(c, c.eax);  // 0071957D push eax
    c.eax = R32(0x921FDCu);  // 0071957E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 00719583 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 0071958A sub esp, 0x64
    ua = c.eax;
    Push(c, c.ebx);  // 0071958F push ebx
    Push(c, c.ebp);  // 00719590 push ebp
    Push(c, c.esi);  // 00719591 push esi
    Push(c, c.edi);  // 00719592 push edi
    if (ua != 0) {  // 00719593 jz 0x0071959A
        c.eax = c.eax + 0x4u;  // 00719595 add eax, 0x04
        goto loc_0071959C;  // 00719598 jmp 0x0071959C
    }
    c.eax = 0u;  // 0071959A xor eax, eax
loc_0071959C:
    c.ebp = R32(c.esp + 0x8Cu);  // 0071959C mov ebp, [esp+0x8C]
    c.eax = R32(c.eax);  // 007195A3 mov eax, [eax]
    Push(c, c.ebp);  // 007195A5 push ebp
    Push(c, c.eax);  // 007195A6 push eax
    CallAt(c, R32(0x922188u), 0x007195AD);  // 007195A7 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 007195AD add esp, 0x08
    Push(c, 0x83AB98u);  // 007195B0 push 0x83AB98
    c.ecx = c.esp + 0x90u;  // 007195B5 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x007195C1);  // 007195BC call 0x0011EB50
    c.edi = R32(c.esp + 0x88u);  // 007195C1 mov edi, [esp+0x88]
    c.eax = c.esp + 0x50u;  // 007195C8 lea eax, [esp+0x50]
    Push(c, c.edi);  // 007195CC push edi
    Push(c, c.eax);  // 007195CD push eax
    W32(c.esp + 0x84u, 0x0u);  // 007195CE mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x922B20u), 0x007195DF);  // 007195D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007195DF mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 007195E1 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 007195E5 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 007195E8 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 007195EC mov eax, [eax+0x08]
    Push(c, 0x0u);  // 007195EF push 0x00
    c.ecx = c.esp + 0x30u;  // 007195F1 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 007195F5 push ecx
    c.edx = c.esp + 0x9Cu;  // 007195F6 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 007195FD push edx
    W32(c.esp + 0x40u, c.eax);  // 007195FE mov [esp+0x40], eax
    CallAt(c, R32(0x9222F0u), 0x00719608);  // 00719602 call [0x009222F0]
    c.esi = c.eax;  // 00719608 mov esi, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0071960A or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0071960D add esp, 0x14
    c.ecx = c.esp + 0x8Cu;  // 00719610 lea ecx, [esp+0x8C]
    W32(c.esp + 0x10u, c.esi);  // 00719617 mov [esp+0x10], esi
    W32(c.esp + 0x7Cu, c.ebx);  // 0071961B mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x00719624);  // 0071961F call 0x0011D640
    Push(c, 0x81BE5Cu);  // 00719624 push 0x81BE5C
    c.ecx = c.esp + 0x90u;  // 00719629 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x00719635);  // 00719630 call 0x0011EB50
    Push(c, 0x0u);  // 00719635 push 0x00
    c.eax = c.esp + 0x90u;  // 00719637 lea eax, [esp+0x90]
    Push(c, c.eax);  // 0071963E push eax
    Push(c, c.esi);  // 0071963F push esi
    W32(c.esp + 0x88u, 0x1u);  // 00719640 mov dword ptr [esp+0x88], 0x01
    CallAt(c, R32(0x922548u), 0x00719651);  // 0071964B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00719651 add esp, 0x0C
    c.ecx = c.esp + 0x8Cu;  // 00719654 lea ecx, [esp+0x8C]
    W32(c.esp + 0x7Cu, c.ebx);  // 0071965B mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x00719664);  // 0071965F call 0x0011D640
    Push(c, 0x10u);  // 00719664 push 0x10
    CallAt(c, R32(0x922928u), 0x0071966C);  // 00719666 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071966C add esp, 0x04
    if (c.eax != 0) {  // 00719671 jz 0x00719688
        W32(c.eax, 0x7F4B00u);  // 00719673 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x6DEF00u);  // 00719679 mov dword ptr [eax+0x04], 0x6DEF00
        W32(c.eax + 0x8u, c.esi);  // 00719680 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00719683 mov [eax+0x0C], ebp
        goto loc_0071968A;  // 00719686 jmp 0x0071968A
    }
    c.eax = 0u;  // 00719688 xor eax, eax
loc_0071968A:
    Push(c, 0x0u);  // 0071968A push 0x00
    Push(c, c.eax);  // 0071968C push eax
    Push(c, c.esi);  // 0071968D push esi
    Push(c, 0x0u);  // 0071968E push 0x00
    Push(c, 0x0u);  // 00719690 push 0x00
    Push(c, 0x0u);  // 00719692 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071969A);  // 00719694 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071969A add esp, 0x18
    Push(c, 0x81A308u);  // 0071969D push 0x81A308
    c.ecx = c.esp + 0x90u;  // 007196A2 lea ecx, [esp+0x90]
    W32(c.esp + 0x18u, 0xC4C2DE13u);  // 007196A9 mov dword ptr [esp+0x18], 0xC4C2DE13
    CallAt(c, 0x0011EB50, 0x007196B6);  // 007196B1 call 0x0011EB50
    c.ecx = c.esp + 0x8Cu;  // 007196B6 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 007196BD push ecx
    Push(c, c.esi);  // 007196BE push esi
    W32(c.esp + 0x84u, 0x2u);  // 007196BF mov dword ptr [esp+0x84], 0x02
    CallAt(c, R32(0x9225F0u), 0x007196D0);  // 007196CA call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 007196D0 add esp, 0x08
    c.ecx = c.esp + 0x8Cu;  // 007196D3 lea ecx, [esp+0x8C]
    W32(c.esp + 0x7Cu, c.ebx);  // 007196DA mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x007196E3);  // 007196DE call 0x0011D640
    Push(c, 0x7FC068u);  // 007196E3 push 0x7FC068
    c.ecx = c.esp + 0x90u;  // 007196E8 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x007196F4);  // 007196EF call 0x0011EB50
    Push(c, c.ecx);  // 007196F4 push ecx
    c.edx = c.esp + 0x90u;  // 007196F5 lea edx, [esp+0x90]
    c.ecx = c.esp;  // 007196FC mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007196FE mov [esp+0x20], esp
    Push(c, c.edx);  // 00719702 push edx
    W32(c.esp + 0x84u, 0x3u);  // 00719703 mov dword ptr [esp+0x84], 0x03
    CallAt(c, 0x0011D5E0, 0x00719713);  // 0071970E call 0x0011D5E0
    Push(c, c.esi);  // 00719713 push esi
    CallAt(c, R32(0x922C44u), 0x0071971A);  // 00719714 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071971A add esp, 0x08
    c.ecx = c.esp + 0x8Cu;  // 0071971D lea ecx, [esp+0x8C]
    W32(c.esp + 0x7Cu, c.ebx);  // 00719724 mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x0071972D);  // 00719728 call 0x0011D640
    Push(c, 0x81C604u);  // 0071972D push 0x81C604
    c.ecx = c.esp + 0x90u;  // 00719732 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x0071973E);  // 00719739 call 0x0011EB50
    Push(c, c.ecx);  // 0071973E push ecx
    c.eax = c.esp + 0x90u;  // 0071973F lea eax, [esp+0x90]
    c.ecx = c.esp;  // 00719746 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00719748 mov [esp+0x20], esp
    Push(c, c.eax);  // 0071974C push eax
    W32(c.esp + 0x84u, 0x4u);  // 0071974D mov dword ptr [esp+0x84], 0x04
    CallAt(c, 0x0011D5E0, 0x0071975D);  // 00719758 call 0x0011D5E0
    Push(c, c.esi);  // 0071975D push esi
    CallAt(c, R32(0x922B54u), 0x00719764);  // 0071975E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00719764 add esp, 0x08
    c.ecx = c.esp + 0x8Cu;  // 00719767 lea ecx, [esp+0x8C]
    W32(c.esp + 0x7Cu, c.ebx);  // 0071976E mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x00719777);  // 00719772 call 0x0011D640
    Push(c, 0x7F5C28u);  // 00719777 push 0x7F5C28
    c.ecx = c.esp + 0x90u;  // 0071977C lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x00719788);  // 00719783 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00719788 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x8Cu;  // 00719790 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 00719797 push ecx
    c.edx = c.esp + 0x28u;  // 00719798 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0071979C push edx
    Push(c, c.edi);  // 0071979D push edi
    W32(c.esp + 0x88u, 0x5u);  // 0071979E mov dword ptr [esp+0x88], 0x05
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007197A9 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 007197AF movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007197B5 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x007197C1);  // 007197BB call [0x0092261C]
    c.ecx = R32(c.esp + 0x30u);  // 007197C1 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 007197C5 mov edx, [esp+0x34]
    c.eax = c.esp;  // 007197C9 mov eax, esp
    W32(c.eax, c.ecx);  // 007197CB mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 007197CD mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 007197D1 mov [eax+0x04], edx
    Push(c, c.esi);  // 007197D4 push esi
    W32(c.eax + 0x8u, c.ecx);  // 007197D5 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x007197DE);  // 007197D8 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 007197DE add esp, 0x10
    c.ecx = c.esp + 0x8Cu;  // 007197E1 lea ecx, [esp+0x8C]
    W32(c.esp + 0x7Cu, c.ebx);  // 007197E8 mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x007197F1);  // 007197EC call 0x0011D640
    Push(c, 0x7F5C28u);  // 007197F1 push 0x7F5C28
    c.ecx = c.esp + 0x90u;  // 007197F6 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x00719802);  // 007197FD call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00719802 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x8Cu;  // 0071980A lea edx, [esp+0x8C]
    Push(c, c.edx);  // 00719811 push edx
    c.eax = c.esp + 0x28u;  // 00719812 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00719816 push eax
    Push(c, c.edi);  // 00719817 push edi
    W32(c.esp + 0x88u, 0x6u);  // 00719818 mov dword ptr [esp+0x88], 0x06
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00719823 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00719829 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071982F movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x0071983B);  // 00719835 call [0x00922620]
    c.edx = R32(c.esp + 0x30u);  // 0071983B mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 0071983F mov eax, [esp+0x34]
    c.ecx = c.esp;  // 00719843 mov ecx, esp
    W32(c.ecx, c.edx);  // 00719845 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 00719847 mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 0071984B mov [ecx+0x04], eax
    Push(c, c.esi);  // 0071984E push esi
    W32(c.ecx + 0x8u, c.edx);  // 0071984F mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00719858);  // 00719852 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00719858 add esp, 0x10
    c.ecx = c.esp + 0x8Cu;  // 0071985B lea ecx, [esp+0x8C]
    W32(c.esp + 0x7Cu, c.ebx);  // 00719862 mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x0071986B);  // 00719866 call 0x0011D640
    c.ebp = 0x54E3B2B6u;  // 0071986B mov ebp, 0x54E3B2B6
loc_00719870:
    c.eax = c.esp + 0x18u;  // 00719870 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00719874 push eax
    c.ecx = c.esp + 0x14u;  // 00719875 lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x0071987E);  // 00719879 call 0x0011A170
    Push(c, c.eax);  // 0071987E push eax
    c.ecx = c.esp + 0x24u;  // 0071987F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00719883 push ecx
    W32(c.esp + 0x84u, 0x7u);  // 00719884 mov dword ptr [esp+0x84], 0x07
    CallAt(c, 0x0011D8B0, 0x00719894);  // 0071988F call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00719894 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071989A add esp, 0x08
    Push(c, c.eax);  // 0071989D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0071989E add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x007198A9);  // 007198A4 call 0x004641E0
    c.edi = c.eax;  // 007198A9 mov edi, eax
    c.edx = c.esp + 0x14u;  // 007198AB lea edx, [esp+0x14]
    Push(c, c.edx);  // 007198AF push edx
    c.eax = c.esp + 0x90u;  // 007198B0 lea eax, [esp+0x90]
    Push(c, c.eax);  // 007198B7 push eax
    c.ecx = c.edi;  // 007198B8 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007198BF);  // 007198BA call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 007198BF mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x8Cu);  // 007198C2 mov eax, [esp+0x8C]
    if (c.eax == c.ecx) {  // 007198CB jnz 0x007198F7
        c.ecx = c.esp + 0x24u;  // 007198CD lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 007198D1 push ecx
        c.edx = c.esp + 0x34u;  // 007198D2 lea edx, [esp+0x34]
        Push(c, c.edx);  // 007198D6 push edx
        c.ecx = c.edi;  // 007198D7 mov ecx, edi
        W32(c.esp + 0x2Cu, 0xC4C2DE13u);  // 007198D9 mov dword ptr [esp+0x2C], 0xC4C2DE13
        W32(c.esp + 0x30u, 0x0u);  // 007198E1 mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x004608A0, 0x007198EE);  // 007198E9 call 0x004608A0
        c.eax = R32(c.eax);  // 007198EE mov eax, [eax]
        W32(c.esp + 0x8Cu, c.eax);  // 007198F0 mov [esp+0x8C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 007198F7 mov edi, [eax+0x0C]
    c.eax = c.esp + 0x5Cu;  // 007198FA lea eax, [esp+0x5C]
    Push(c, c.esi);  // 007198FE push esi
    Push(c, c.eax);  // 007198FF push eax
    CallAt(c, R32(0x922BA0u), 0x00719906);  // 00719900 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00719906 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00719908 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071990C mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0071990F mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00719913 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 00719916 lea ecx, [esp+0x70]
    Push(c, c.esi);  // 0071991A push esi
    Push(c, c.ecx);  // 0071991B push ecx
    W32(c.esp + 0x50u, c.eax);  // 0071991C mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x00719926);  // 00719920 call [0x00922B20]
    c.edx = R32(c.eax);  // 00719926 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 00719928 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071992C mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0071992F mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 00719933 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00719936 push edi
    c.eax = c.esp + 0x4Cu;  // 00719937 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0071993B push eax
    c.ecx = c.esp + 0x5Cu;  // 0071993C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00719940 push ecx
    Push(c, 0x54E3B2B6u);  // 00719941 push 0x54E3B2B6
    Push(c, c.esi);  // 00719946 push esi
    W32(c.esp + 0x70u, c.edx);  // 00719947 mov [esp+0x70], edx
    CallAt(c, R32(0x9224C0u), 0x00719951);  // 0071994B call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00719951 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00719954 lea ecx, [esp+0x18]
    W32(c.esp + 0x7Cu, c.ebx);  // 00719958 mov [esp+0x7C], ebx
    CallAt(c, 0x0011D640, 0x00719961);  // 0071995C call 0x0011D640
    Push(c, c.ebp);  // 00719961 push ebp
    Push(c, c.ecx);  // 00719962 push ecx
    c.eax = c.esp;  // 00719963 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00719965 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00719969 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00719970);  // 0071996B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00719970 add esp, 0x08
    goto loc_00719870;  // 00719973 jmp 0x00719870
}

// BroLvl_mons1_FenceKickOpen (0071B000): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrCall_ScrEnt_GetAnimname, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname ("kick_open"), the script interface's ScrSentient_GetFloat_18, _ftol, the script interface's ScrSentient_SetFloat_18, BroLvl_mons1_RunWithOneEntryArray ("fence_kick"), BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2D50, BroLvl_mons1_RunWithOneEntryArray_6F3080, Scr_StartThread_ent_str_f_f_ORAN, the script interface's GScr_ConnectPaths, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's Scr_QueueNotify, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's ScrEnt_SetAnimname, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrSentient_SetFloat_18 (notify hashes 0xFFFFFFFF, 0x4C202FDE, 0x555635D6, 0x40800000, 0x13C262B5, 0xD05D7824, 0x54E3B2B6, 0xF3E42C21); in an SEH frame, its script strings released
void BroLvl_mons1_FenceKickOpen(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0071B000 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0071B006 push 0xFFFFFFFF
    Push(c, 0x363580u);  // 0071B008 push 0x363580
    Push(c, c.eax);  // 0071B00D push eax
    W32(c.fs_base, c.esp);  // 0071B00E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0071B015 sub esp, 0x40
    Push(c, c.ebp);  // 0071B018 push ebp
    Push(c, c.esi);  // 0071B019 push esi
    c.esi = R32(c.esp + 0x5Cu);  // 0071B01A mov esi, [esp+0x5C]
    Push(c, c.edi);  // 0071B01E push edi
    Push(c, c.esi);  // 0071B01F push esi
    CallAt(c, 0x0011DB20, 0x0071B025);  // 0071B020 call 0x0011DB20
    c.edi = c.eax;  // 0071B025 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0071B027 add esp, 0x04
    if (c.edi == 0) {  // 0071B02C jnz 0x0071B033
        c.edi = 0x922E94u;  // 0071B02E mov edi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 0071B033 push 0x4C202FDE
    c.ecx = c.edi;  // 0071B038 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0071B03F);  // 0071B03A call 0x0011DB70
    if (c.eax == 0) {  // 0071B041 jnz 0x0071B05D
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0071B043 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x60u, uint8_t((c.eax & 0xFF)));  // 0071B048 mov byte ptr [esp+0x60], al
        c.ecx = R32(c.esp + 0x60u);  // 0071B04C mov ecx, [esp+0x60]
        Push(c, c.ecx);  // 0071B050 push ecx
        Push(c, 0x4C202FDEu);  // 0071B051 push 0x4C202FDE
        c.ecx = c.edi;  // 0071B056 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0071B05D);  // 0071B058 call 0x0011EA10
    }
    c.edx = c.esp + 0xCu;  // 0071B05D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0071B061 push edx
    c.ecx = c.esp + 0x64u;  // 0071B062 lea ecx, [esp+0x64]
    W8(c.eax, uint8_t(0x1u));  // 0071B066 mov byte ptr [eax], 0x01
    W32(c.esp + 0x64u, c.esi);  // 0071B069 mov [esp+0x64], esi
    CallAt(c, 0x0011A170, 0x0071B072);  // 0071B06D call 0x0011A170
    Push(c, c.eax);  // 0071B072 push eax
    Push(c, c.esi);  // 0071B073 push esi
    W32(c.esp + 0x5Cu, 0x0u);  // 0071B074 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011DB20, 0x0071B081);  // 0071B07C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0071B081 add esp, 0x04
    if (c.eax == 0) {  // 0071B086 jnz 0x0071B08D
        c.eax = 0x922E94u;  // 0071B088 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0071B08D push 0x555635D6
    c.ecx = c.eax;  // 0071B092 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0071B099);  // 0071B094 call 0x00458DA0
    c.ecx = c.eax;  // 0071B099 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0071B0A0);  // 0071B09B call 0x0011D600
    c.edi = c.edi | 0xFFFFFFFFu;  // 0071B0A0 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 0071B0A3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, c.edi);  // 0071B0A7 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x0071B0B0);  // 0071B0AB call 0x0011D640
    Push(c, 0x814AD8u);  // 0071B0B0 push 0x814AD8
    c.ecx = c.esp + 0x64u;  // 0071B0B5 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x0071B0BE);  // 0071B0B9 call 0x0011EB50
    Push(c, c.ecx);  // 0071B0BE push ecx
    c.eax = c.esp + 0x64u;  // 0071B0BF lea eax, [esp+0x64]
    c.ecx = c.esp;  // 0071B0C3 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0071B0C5 mov [esp+0x10], esp
    Push(c, c.eax);  // 0071B0C9 push eax
    W32(c.esp + 0x5Cu, 0x1u);  // 0071B0CA mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011D5E0, 0x0071B0D7);  // 0071B0D2 call 0x0011D5E0
    Push(c, c.esi);  // 0071B0D7 push esi
    CallAt(c, R32(0x922C44u), 0x0071B0DE);  // 0071B0D8 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071B0DE add esp, 0x08
    c.ecx = c.esp + 0x60u;  // 0071B0E1 lea ecx, [esp+0x60]
    W32(c.esp + 0x54u, c.edi);  // 0071B0E5 mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x0071B0EE);  // 0071B0E9 call 0x0011D640
    Push(c, c.esi);  // 0071B0EE push esi
    CallAt(c, R32(0x922DF0u), 0x0071B0F5);  // 0071B0EF call [0x00922DF0]
    CallAt(c, 0x001F0BF4, 0x0071B0FA);  // 0071B0F5 call 0x001F0BF4
    Push(c, 0x40800000u);  // 0071B0FA push 0x40800000
    Push(c, c.esi);  // 0071B0FF push esi
    W32(c.esp + 0x18u, c.eax);  // 0071B100 mov [esp+0x18], eax
    CallAt(c, R32(0x922DF4u), 0x0071B10A);  // 0071B104 call [0x00922DF4]
    c.esp = c.esp + 0xCu;  // 0071B10A add esp, 0x0C
    Push(c, 0x81BA60u);  // 0071B10D push 0x81BA60
    c.ecx = c.esp + 0x14u;  // 0071B112 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0071B11B);  // 0071B116 call 0x0011EB50
    Push(c, c.ecx);  // 0071B11B push ecx
    c.eax = c.esp;  // 0071B11C mov eax, esp
    W32(c.esp + 0x58u, 0x2u);  // 0071B11E mov dword ptr [esp+0x58], 0x02
    W32(c.esp + 0x64u, c.esp);  // 0071B126 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0071B12A mov [eax], esi
    CallAt(c, 0x006F2FF0, 0x0071B131);  // 0071B12C call 0x006F2FF0
    c.ecx = R32(c.esp + 0x68u);  // 0071B131 mov ecx, [esp+0x68]
    c.esp = c.esp + 0x4u;  // 0071B135 add esp, 0x04
    Push(c, c.ecx);  // 0071B138 push ecx
    Push(c, c.ecx);  // 0071B139 push ecx
    c.ecx = c.esp;  // 0071B13A mov ecx, esp
    W32(c.esp + 0x68u, c.esp);  // 0071B13C mov [esp+0x68], esp
    Push(c, 0x922E90u);  // 0071B140 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0071B14A);  // 0071B145 call 0x0011D5E0
    c.eax = 0x13C262B5u;  // 0071B14A mov eax, 0x13C262B5
    Push(c, c.eax);  // 0071B14F push eax
    Push(c, c.ecx);  // 0071B150 push ecx
    c.eax = c.esp;  // 0071B151 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 0071B153 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 0071B157 mov [eax], esi
    CallAt(c, 0x006F2D50, 0x0071B15E);  // 0071B159 call 0x006F2D50
    c.esp = c.esp + 0xCu;  // 0071B15E add esp, 0x0C
    c.eax = c.esp;  // 0071B161 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0071B163 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0071B167 mov [eax], esi
    CallAt(c, 0x006F3080, 0x0071B16E);  // 0071B169 call 0x006F3080
    c.esp = c.esp + 0x4u;  // 0071B16E add esp, 0x04
    c.edx = c.esp + 0x64u;  // 0071B171 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0071B175 push edx
    Push(c, 0x922E90u);  // 0071B176 push 0x922E90
    c.eax = c.esp + 0x68u;  // 0071B17B lea eax, [esp+0x68]
    Push(c, c.eax);  // 0071B17F push eax
    Push(c, c.ecx);  // 0071B180 push ecx
    c.eax = c.esp;  // 0071B181 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0071B183 mov [esp+0x24], esp
    Push(c, 0x6EE880u);  // 0071B187 push 0x6EE880
    Push(c, 0x0u);  // 0071B18C push 0x00
    Push(c, 0x0u);  // 0071B18E push 0x00
    Push(c, 0x0u);  // 0071B190 push 0x00
    Push(c, 0x0u);  // 0071B192 push 0x00
    W32(c.esp + 0x84u, 0x13C262B5u);  // 0071B194 mov dword ptr [esp+0x84], 0x13C262B5
    W32(c.eax, c.esi);  // 0071B19F mov [eax], esi
    CallAt(c, 0x004B05C0, 0x0071B1A6);  // 0071B1A1 call 0x004B05C0
    c.edi = R32(c.esp + 0x8Cu);  // 0071B1A6 mov edi, [esp+0x8C]
    Push(c, c.edi);  // 0071B1AD push edi
    CallAt(c, R32(0x922574u), 0x0071B1B4);  // 0071B1AE call [0x00922574]
    c.esp = c.esp + 0x28u;  // 0071B1B4 add esp, 0x28
    c.ecx = c.esp + 0x64u;  // 0071B1B7 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0071B1BB push ecx
    c.ecx = R32(0x921FDCu);  // 0071B1BC mov ecx, [0x00921FDC]
    c.ebp = 0x74645E4u;  // 0071B1C2 mov ebp, 0x74645E4
    c.ecx = c.ecx + 0x238u;  // 0071B1C7 add ecx, 0x238
    W32(c.esp + 0x68u, c.ebp);  // 0071B1CD mov [esp+0x68], ebp
    CallAt(c, 0x00461120, 0x0071B1D6);  // 0071B1D1 call 0x00461120
    Push(c, c.eax);  // 0071B1D6 push eax
    Push(c, c.edi);  // 0071B1D7 push edi
    CallAt(c, R32(0x9225F0u), 0x0071B1DE);  // 0071B1D8 call [0x009225F0]
    c.ecx = R32(0x921FDCu);  // 0071B1DE mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071B1E4 add esp, 0x08
    c.edx = c.esp + 0x64u;  // 0071B1E7 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0071B1EB push edx
    c.ecx = c.ecx + 0x19Cu;  // 0071B1EC add ecx, 0x19C
    W32(c.esp + 0x64u, 0xD05D7824u);  // 0071B1F2 mov dword ptr [esp+0x64], 0xD05D7824
    W32(c.esp + 0x68u, c.ebp);  // 0071B1FA mov [esp+0x68], ebp
    CallAt(c, 0x004641E0, 0x0071B203);  // 0071B1FE call 0x004641E0
    c.ebp = c.eax;  // 0071B203 mov ebp, eax
    c.eax = c.esp + 0x60u;  // 0071B205 lea eax, [esp+0x60]
    Push(c, c.eax);  // 0071B209 push eax
    c.ecx = c.esp + 0x68u;  // 0071B20A lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0071B20E push ecx
    c.ecx = c.ebp;  // 0071B20F mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0071B216);  // 0071B211 call 0x0045E6D0
    c.eax = R32(c.ebp + 0x8u);  // 0071B216 mov eax, [ebp+0x08]
    c.ecx = R32(c.esp + 0x64u);  // 0071B219 mov ecx, [esp+0x64]
    if (c.ecx == c.eax) {  // 0071B21F jnz 0x0071B244
        c.edx = c.esp + 0x14u;  // 0071B221 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0071B225 push edx
        c.eax = c.esp + 0x24u;  // 0071B226 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0071B22A push eax
        c.ecx = c.ebp;  // 0071B22B mov ecx, ebp
        W32(c.esp + 0x1Cu, 0xD05D7824u);  // 0071B22D mov dword ptr [esp+0x1C], 0xD05D7824
        W32(c.esp + 0x20u, 0x0u);  // 0071B235 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x0071B242);  // 0071B23D call 0x004608A0
        c.ecx = R32(c.eax);  // 0071B242 mov ecx, [eax]
    }
    c.ebp = R32(c.ecx + 0xCu);  // 0071B244 mov ebp, [ecx+0x0C]
    c.ecx = c.esp + 0x14u;  // 0071B247 lea ecx, [esp+0x14]
    Push(c, c.edi);  // 0071B24B push edi
    Push(c, c.ecx);  // 0071B24C push ecx
    CallAt(c, R32(0x922BA0u), 0x0071B253);  // 0071B24D call [0x00922BA0]
    c.edx = R32(c.eax);  // 0071B253 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0071B255 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071B259 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0071B25C mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0071B260 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 0071B263 lea eax, [esp+0x48]
    Push(c, c.edi);  // 0071B267 push edi
    Push(c, c.eax);  // 0071B268 push eax
    W32(c.esp + 0x40u, c.edx);  // 0071B269 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x0071B273);  // 0071B26D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0071B273 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0071B275 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0071B279 mov edx, [eax+0x04]
    Push(c, c.ebp);  // 0071B27C push ebp
    W32(c.esp + 0x4Cu, c.edx);  // 0071B27D mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0071B281 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0071B284 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0071B288 push ecx
    c.edx = c.esp + 0x4Cu;  // 0071B289 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0071B28D push edx
    Push(c, 0x54E3B2B6u);  // 0071B28E push 0x54E3B2B6
    Push(c, c.edi);  // 0071B293 push edi
    W32(c.esp + 0x60u, c.eax);  // 0071B294 mov [esp+0x60], eax
    CallAt(c, R32(0x9224C0u), 0x0071B29E);  // 0071B298 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0071B29E add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0071B2A1 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0071B2A6 push eax
    Push(c, c.ecx);  // 0071B2A7 push ecx
    c.eax = c.esp;  // 0071B2A8 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0071B2AA mov [esp+0x6C], esp
    W32(c.eax, c.edi);  // 0071B2AE mov [eax], edi
    CallAt(c, 0x0011E570, 0x0071B2B5);  // 0071B2B0 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0071B2B5 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071B2BA add esp, 0x08
    if (c.eax != 0) {  // 0071B2BF jz 0x0071B2C6
        c.eax = c.eax + 0x4u;  // 0071B2C1 add eax, 0x04
        goto loc_0071B2C8;  // 0071B2C4 jmp 0x0071B2C8
    }
    c.eax = 0u;  // 0071B2C6 xor eax, eax
loc_0071B2C8:
    c.eax = R32(c.eax);  // 0071B2C8 mov eax, [eax]
    Push(c, 0xF3E42C21u);  // 0071B2CA push 0xF3E42C21
    Push(c, c.eax);  // 0071B2CF push eax
    CallAt(c, R32(0x9221A4u), 0x0071B2D6);  // 0071B2D0 call [0x009221A4]
    Push(c, c.esi);  // 0071B2D6 push esi
    CallAt(c, 0x0011DB20, 0x0071B2DC);  // 0071B2D7 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 0071B2DC add esp, 0x0C
    if (c.eax == 0) {  // 0071B2E1 jnz 0x0071B2E8
        c.eax = 0x922E94u;  // 0071B2E3 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 0071B2E8 push 0x555635D6
    c.ecx = c.eax;  // 0071B2ED mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0071B2F4);  // 0071B2EF call 0x00458DA0
    Push(c, c.ecx);  // 0071B2F4 push ecx
    c.ecx = c.esp;  // 0071B2F5 mov ecx, esp
    W32(c.esp + 0x68u, c.esp);  // 0071B2F7 mov [esp+0x68], esp
    Push(c, c.eax);  // 0071B2FB push eax
    CallAt(c, 0x0011D5E0, 0x0071B301);  // 0071B2FC call 0x0011D5E0
    Push(c, c.esi);  // 0071B301 push esi
    CallAt(c, R32(0x922C44u), 0x0071B308);  // 0071B302 call [0x00922C44]
    Push(c, c.esi);  // 0071B308 push esi
    CallAt(c, 0x0011DB20, 0x0071B30E);  // 0071B309 call 0x0011DB20
    c.edi = c.eax;  // 0071B30E mov edi, eax
    c.esp = c.esp + 0xCu;  // 0071B310 add esp, 0x0C
    if (c.edi == 0) {  // 0071B315 jnz 0x0071B31C
        c.edi = 0x922E94u;  // 0071B317 mov edi, 0x922E94
    }
    Push(c, 0x4C202FDEu);  // 0071B31C push 0x4C202FDE
    c.ecx = c.edi;  // 0071B321 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0071B328);  // 0071B323 call 0x0011DB70
    if (c.eax == 0) {  // 0071B32A jnz 0x0071B346
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0071B32C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x64u, uint8_t((c.eax & 0xFF)));  // 0071B331 mov byte ptr [esp+0x64], al
        c.ecx = R32(c.esp + 0x64u);  // 0071B335 mov ecx, [esp+0x64]
        Push(c, c.ecx);  // 0071B339 push ecx
        Push(c, 0x4C202FDEu);  // 0071B33A push 0x4C202FDE
        c.ecx = c.edi;  // 0071B33F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0071B346);  // 0071B341 call 0x0011EA10
    }
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0071B346 fild [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0071B34A mov byte ptr [eax], 0x00
    FstpF(c, c.esp + 0x64u);  // 0071B34D fstp [esp+0x64]
    c.edx = R32(c.esp + 0x64u);  // 0071B351 mov edx, [esp+0x64]
    Push(c, c.edx);  // 0071B355 push edx
    Push(c, c.esi);  // 0071B356 push esi
    CallAt(c, R32(0x922DF4u), 0x0071B35D);  // 0071B357 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0071B35D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0071B360 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0071B364 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071B371);  // 0071B36C call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 0071B371 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 0071B375 pop edi
    c.esi = Pop(c);  // 0071B376 pop esi
    W32(c.fs_base, c.ecx);  // 0071B377 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0071B37E pop ebp
    c.esp = c.esp + 0x4Cu;  // 0071B37F add esp, 0x4C
    return Ret(c);  // 0071B382 ret
}

// BroLvl_mons1_Truck1Driver (0071B960): calls the script interface's GScr_GetEntArray ("truck1"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInffall_Multi_4M"), the script interface's ScrEnt_SetAnimname ("driver"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_driver"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's ScrEnt_SetAnimname ("truck"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_mons1_Truck1Driver(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0071B960 push 0xFFFFFFFF
    Push(c, 0x36365Cu);  // 0071B962 push 0x36365C
    c.eax = R32(c.fs_base);  // 0071B967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071B96D push eax
    W32(c.fs_base, c.esp);  // 0071B96E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0071B975 sub esp, 0x28
    Push(c, c.ebx);  // 0071B978 push ebx
    Push(c, c.esi);  // 0071B979 push esi
    Push(c, c.edi);  // 0071B97A push edi
    Push(c, 0x81C73Cu);  // 0071B97B push 0x81C73C
    c.ecx = c.esp + 0x10u;  // 0071B980 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0071B989);  // 0071B984 call 0x0011EB50
    Push(c, 0x0u);  // 0071B989 push 0x00
    Push(c, 0x0u);  // 0071B98B push 0x00
    Push(c, 0x0u);  // 0071B98D push 0x00
    c.eax = c.esp + 0x18u;  // 0071B98F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0071B993 push 0xD786B4C
    Push(c, c.eax);  // 0071B998 push eax
    W32(c.esp + 0x50u, 0x0u);  // 0071B999 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x0071B9A7);  // 0071B9A1 call [0x009221C4]
    c.ecx = R32(0x921FDCu);  // 0071B9A7 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x84Cu, c.eax);  // 0071B9AD mov [ecx+0x84C], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 0071B9B3 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0071B9B6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0071B9B9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0071B9BD mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071B9C6);  // 0071B9C1 call 0x0011D640
    Push(c, 0x83AB98u);  // 0071B9C6 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 0071B9CB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0071B9D4);  // 0071B9CF call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0071B9D4 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x84Cu);  // 0071B9DA mov eax, [edx+0x84C]
    Push(c, c.eax);  // 0071B9E0 push eax
    c.ecx = c.esp + 0x2Cu;  // 0071B9E1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0071B9E5 push ecx
    W32(c.esp + 0x44u, 0x1u);  // 0071B9E6 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x922B20u), 0x0071B9F4);  // 0071B9EE call [0x00922B20]
    c.edx = R32(c.eax);  // 0071B9F4 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0071B9F6 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0071B9FA mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0071B9FD mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0071BA01 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0071BA04 push 0x00
    c.eax = c.esp + 0x28u;  // 0071BA06 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0071BA0A push eax
    c.ecx = c.esp + 0x1Cu;  // 0071BA0B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071BA0F push ecx
    W32(c.esp + 0x38u, c.edx);  // 0071BA10 mov [esp+0x38], edx
    CallAt(c, R32(0x9222F0u), 0x0071BA1A);  // 0071BA14 call [0x009222F0]
    c.esi = c.eax;  // 0071BA1A mov esi, eax
    c.esp = c.esp + 0x14u;  // 0071BA1C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0071BA1F lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.esi);  // 0071BA23 mov [esp+0x14], esi
    W32(c.esp + 0x3Cu, c.edi);  // 0071BA27 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071BA30);  // 0071BA2B call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071BA30 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x84Cu);  // 0071BA36 mov eax, [edx+0x84C]
    Push(c, c.eax);  // 0071BA3C push eax
    c.ecx = c.esp + 0x2Cu;  // 0071BA3D lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0071BA41 push ecx
    CallAt(c, R32(0x922BA0u), 0x0071BA48);  // 0071BA42 call [0x00922BA0]
    Push(c, c.ecx);  // 0071BA48 push ecx
    c.ecx = R32(c.eax);  // 0071BA49 mov ecx, [eax]
    c.edx = c.esp;  // 0071BA4B mov edx, esp
    W32(c.edx, c.ecx);  // 0071BA4D mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0071BA4F mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0071BA52 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0071BA55 mov [edx+0x04], ecx
    Push(c, c.esi);  // 0071BA58 push esi
    W32(c.edx + 0x8u, c.eax);  // 0071BA59 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0071BA62);  // 0071BA5C call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0071BA62 add esp, 0x10
    Push(c, 0x81BE5Cu);  // 0071BA65 push 0x81BE5C
    c.ecx = c.esp + 0x10u;  // 0071BA6A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0071BA73);  // 0071BA6E call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0071BA73 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0071BA77 push ecx
    Push(c, c.esi);  // 0071BA78 push esi
    W32(c.esp + 0x44u, 0x2u);  // 0071BA79 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x922674u), 0x0071BA87);  // 0071BA81 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0071BA87 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0071BA8A lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0071BA8E mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071BA97);  // 0071BA92 call 0x0011D640
    Push(c, 0x7FC068u);  // 0071BA97 push 0x7FC068
    c.ecx = c.esp + 0x10u;  // 0071BA9C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0071BAA5);  // 0071BAA0 call 0x0011EB50
    Push(c, c.ecx);  // 0071BAA5 push ecx
    c.edx = c.esp + 0x10u;  // 0071BAA6 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 0071BAAA mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071BAAC mov [esp+0x1C], esp
    Push(c, c.edx);  // 0071BAB0 push edx
    W32(c.esp + 0x44u, 0x3u);  // 0071BAB1 mov dword ptr [esp+0x44], 0x03
    CallAt(c, 0x0011D5E0, 0x0071BABE);  // 0071BAB9 call 0x0011D5E0
    Push(c, c.esi);  // 0071BABE push esi
    CallAt(c, R32(0x922C44u), 0x0071BAC5);  // 0071BABF call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071BAC5 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0071BAC8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0071BACC mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071BAD5);  // 0071BAD0 call 0x0011D640
    c.eax = c.esp + 0xCu;  // 0071BAD5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0071BAD9 push eax
    c.ecx = c.esp + 0x18u;  // 0071BADA lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x0071BAE3);  // 0071BADE call 0x0011A170
    Push(c, c.eax);  // 0071BAE3 push eax
    c.ecx = c.esp + 0x1Cu;  // 0071BAE4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071BAE8 push ecx
    W32(c.esp + 0x44u, 0x4u);  // 0071BAE9 mov dword ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D8B0, 0x0071BAF6);  // 0071BAF1 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071BAF6 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071BAFC add esp, 0x08
    Push(c, c.eax);  // 0071BAFF push eax
    c.ecx = c.ecx + 0x238u;  // 0071BB00 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071BB0B);  // 0071BB06 call 0x00461120
    Push(c, c.eax);  // 0071BB0B push eax
    Push(c, c.esi);  // 0071BB0C push esi
    CallAt(c, R32(0x9225F0u), 0x0071BB13);  // 0071BB0D call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071BB13 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0071BB16 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0071BB1A mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071BB23);  // 0071BB1E call 0x0011D640
    Push(c, 0x7F5C28u);  // 0071BB23 push 0x7F5C28
    c.ecx = c.esp + 0x10u;  // 0071BB28 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0071BB31);  // 0071BB2C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0071BB31 xorps xmm0, xmm0
    c.edx = R32(0x921FDCu);  // 0071BB34 mov edx, [0x00921FDC]
    Push(c, 0x0u);  // 0071BB3A push 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0071BB3C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0071BB42 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0071BB48 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0071BB4E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0071BB54 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0071BB5A movss [esp+0x34], xmm0
    c.eax = R32(c.edx + 0x84Cu);  // 0071BB60 mov eax, [edx+0x84C]
    c.ecx = c.esp + 0x20u;  // 0071BB66 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071BB6A push ecx
    c.edx = c.esp + 0x30u;  // 0071BB6B lea edx, [esp+0x30]
    Push(c, c.edx);  // 0071BB6F push edx
    c.ecx = c.esp + 0x18u;  // 0071BB70 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0071BB74 push ecx
    Push(c, c.eax);  // 0071BB75 push eax
    Push(c, c.esi);  // 0071BB76 push esi
    W32(c.esp + 0x54u, 0x5u);  // 0071BB77 mov dword ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9224F4u), 0x0071BB85);  // 0071BB7F call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0071BB85 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0071BB88 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0071BB8C mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071BB95);  // 0071BB90 call 0x0011D640
    c.ebx = R32(0x921FDCu);  // 0071BB95 mov ebx, [0x00921FDC]
    Push(c, 0x10u);  // 0071BB9B push 0x10
    c.ebx = c.ebx + 0x84Cu;  // 0071BB9D add ebx, 0x84C
    CallAt(c, R32(0x922928u), 0x0071BBA9);  // 0071BBA3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071BBA9 add esp, 0x04
    if (c.eax != 0) {  // 0071BBAE jz 0x0071BBC7
        W32(c.eax, 0x7F4A28u);  // 0071BBB0 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x708500u);  // 0071BBB6 mov dword ptr [eax+0x04], 0x708500
        W32(c.eax + 0x8u, c.esi);  // 0071BBBD mov [eax+0x08], esi
        c.edx = R32(c.ebx);  // 0071BBC0 mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 0071BBC2 mov [eax+0x0C], edx
        goto loc_0071BBC9;  // 0071BBC5 jmp 0x0071BBC9
    }
    c.eax = 0u;  // 0071BBC7 xor eax, eax
loc_0071BBC9:
    Push(c, 0x0u);  // 0071BBC9 push 0x00
    Push(c, c.eax);  // 0071BBCB push eax
    Push(c, c.esi);  // 0071BBCC push esi
    Push(c, 0x0u);  // 0071BBCD push 0x00
    Push(c, 0x0u);  // 0071BBCF push 0x00
    Push(c, 0x0u);  // 0071BBD1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071BBD9);  // 0071BBD3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071BBD9 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0071BBDC push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0071BBE1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0071BBEA);  // 0071BBE5 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0071BBEA mov ecx, [0x00921FDC]
    c.eax = c.esp + 0x14u;  // 0071BBF0 lea eax, [esp+0x14]
    c.ebx = 0x6u;  // 0071BBF4 mov ebx, 0x06
    Push(c, c.eax);  // 0071BBF9 push eax
    c.ecx = c.ecx + 0x84Cu;  // 0071BBFA add ecx, 0x84C
    W32(c.esp + 0x40u, c.ebx);  // 0071BC00 mov [esp+0x40], ebx
    CallAt(c, 0x00119E50, 0x0071BC09);  // 0071BC04 call 0x00119E50
    Push(c, 0x0u);  // 0071BC09 push 0x00
    Push(c, 0x0u);  // 0071BC0B push 0x00
    c.ecx = c.esp + 0x14u;  // 0071BC0D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0071BC11 push ecx
    Push(c, c.eax);  // 0071BC12 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 0071BC13 mov byte ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x9221D0u), 0x0071BC1E);  // 0071BC18 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0071BC1E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0071BC21 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0071BC25 mov [esp+0x10], eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0071BC29 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0071BC32);  // 0071BC2D call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0071BC32 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0071BC36 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071BC3F);  // 0071BC3A call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071BC3F mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x84Cu);  // 0071BC45 mov eax, [edx+0x84C]
    Push(c, c.eax);  // 0071BC4B push eax
    CallAt(c, 0x0011DB20, 0x0071BC51);  // 0071BC4C call 0x0011DB20
    c.ebx = c.eax;  // 0071BC51 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0071BC53 add esp, 0x04
    if (c.ebx == 0) {  // 0071BC58 jnz 0x0071BC5F
        c.ebx = 0x922E94u;  // 0071BC5A mov ebx, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0071BC5F push 0xFD2768EA
    c.ecx = c.ebx;  // 0071BC64 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x0071BC6B);  // 0071BC66 call 0x0011DB70
    if (c.eax == 0) {  // 0071BC6D jnz 0x0071BC7C
        Push(c, c.edi);  // 0071BC6F push edi
        Push(c, 0xFD2768EAu);  // 0071BC70 push 0xFD2768EA
        c.ecx = c.ebx;  // 0071BC75 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0071BC7C);  // 0071BC77 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 0071BC7C mov ecx, [esp+0x10]
    Push(c, 0x40A00000u);  // 0071BC80 push 0x40A00000
    W32(c.eax, c.ecx);  // 0071BC85 mov [eax], ecx
    CallAt(c, 0x0011E4F0, 0x0071BC8C);  // 0071BC87 call 0x0011E4F0
    c.edx = R32(0x921FDCu);  // 0071BC8C mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x84Cu);  // 0071BC92 mov eax, [edx+0x84C]
    c.ecx = c.esp + 0x14u;  // 0071BC98 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0071BC9C push ecx
    Push(c, c.eax);  // 0071BC9D push eax
    CallAt(c, R32(0x92287Cu), 0x0071BCA4);  // 0071BC9E call [0x0092287C]
    c.edx = R32(0x921FDCu);  // 0071BCA4 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x84Cu);  // 0071BCAA mov eax, [edx+0x84C]
    Push(c, c.eax);  // 0071BCB0 push eax
    CallAt(c, R32(0x922880u), 0x0071BCB7);  // 0071BCB1 call [0x00922880]
    c.esp = c.esp + 0x10u;  // 0071BCB7 add esp, 0x10
    Push(c, 0x81C734u);  // 0071BCBA push 0x81C734
    c.ecx = c.esp + 0x10u;  // 0071BCBF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0071BCC8);  // 0071BCC3 call 0x0011EB50
    c.ebx = R32(0x921FDCu);  // 0071BCC8 mov ebx, [0x00921FDC]
    Push(c, c.ecx);  // 0071BCCE push ecx
    c.eax = c.esp + 0x10u;  // 0071BCCF lea eax, [esp+0x10]
    c.ecx = c.esp;  // 0071BCD3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071BCD5 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0071BCD9 push eax
    W32(c.esp + 0x44u, 0x8u);  // 0071BCDA mov dword ptr [esp+0x44], 0x08
    c.ebx = c.ebx + 0x84Cu;  // 0071BCE2 add ebx, 0x84C
    CallAt(c, 0x0011D5E0, 0x0071BCED);  // 0071BCE8 call 0x0011D5E0
    c.ecx = R32(c.ebx);  // 0071BCED mov ecx, [ebx]
    Push(c, c.ecx);  // 0071BCEF push ecx
    CallAt(c, R32(0x922C44u), 0x0071BCF6);  // 0071BCF0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0071BCF6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0071BCF9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0071BCFD mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071BD06);  // 0071BD01 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0071BD06 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 0071BD0C lea edx, [esp+0x14]
    Push(c, c.edx);  // 0071BD10 push edx
    c.ecx = c.ecx + 0x84Cu;  // 0071BD11 add ecx, 0x84C
    CallAt(c, 0x0011A170, 0x0071BD1C);  // 0071BD17 call 0x0011A170
    Push(c, c.eax);  // 0071BD1C push eax
    c.eax = c.esp + 0x1Cu;  // 0071BD1D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0071BD21 push eax
    W32(c.esp + 0x44u, 0x9u);  // 0071BD22 mov dword ptr [esp+0x44], 0x09
    CallAt(c, 0x0011D8B0, 0x0071BD2F);  // 0071BD2A call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 0071BD2F mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0071BD35 add esp, 0x08
    Push(c, c.eax);  // 0071BD38 push eax
    c.ecx = c.ecx + 0x238u;  // 0071BD39 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0071BD44);  // 0071BD3F call 0x00461120
    c.ecx = R32(0x921FDCu);  // 0071BD44 mov ecx, [0x00921FDC]
    c.ecx = R32(c.ecx + 0x84Cu);  // 0071BD4A mov ecx, [ecx+0x84C]
    Push(c, c.eax);  // 0071BD50 push eax
    Push(c, c.ecx);  // 0071BD51 push ecx
    CallAt(c, R32(0x9225F0u), 0x0071BD58);  // 0071BD52 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0071BD58 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0071BD5B lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 0071BD5F mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0071BD68);  // 0071BD63 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071BD68 mov edx, [0x00921FDC]
    c.edi = R32(c.edx + 0x84Cu);  // 0071BD6E mov edi, [edx+0x84C]
    Push(c, 0xCu);  // 0071BD74 push 0x0C
    CallAt(c, R32(0x922928u), 0x0071BD7C);  // 0071BD76 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071BD7C add esp, 0x04
    if (c.eax != 0) {  // 0071BD81 jz 0x0071BD95
        W32(c.eax, 0x7F5BA0u);  // 0071BD83 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71A450u);  // 0071BD89 mov dword ptr [eax+0x04], 0x71A450
        W32(c.eax + 0x8u, c.edi);  // 0071BD90 mov [eax+0x08], edi
        goto loc_0071BD97;  // 0071BD93 jmp 0x0071BD97
    }
    c.eax = 0u;  // 0071BD95 xor eax, eax
loc_0071BD97:
    Push(c, 0x0u);  // 0071BD97 push 0x00
    Push(c, c.eax);  // 0071BD99 push eax
    Push(c, c.edi);  // 0071BD9A push edi
    Push(c, 0x0u);  // 0071BD9B push 0x00
    Push(c, 0x0u);  // 0071BD9D push 0x00
    Push(c, 0x0u);  // 0071BD9F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071BDA7);  // 0071BDA1 call [0x0092216C]
    Push(c, 0x42C80000u);  // 0071BDA7 push 0x42C80000
    CallAt(c, 0x0011E4F0, 0x0071BDB1);  // 0071BDAC call 0x0011E4F0
    Push(c, c.esi);  // 0071BDB1 push esi
    CallAt(c, R32(0x922540u), 0x0071BDB8);  // 0071BDB2 call [0x00922540]
    c.ecx = R32(c.esp + 0x54u);  // 0071BDB8 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x20u;  // 0071BDBC add esp, 0x20
    c.edi = Pop(c);  // 0071BDBF pop edi
    c.esi = Pop(c);  // 0071BDC0 pop esi
    W32(c.fs_base, c.ecx);  // 0071BDC1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071BDC8 pop ebx
    c.esp = c.esp + 0x34u;  // 0071BDC9 add esp, 0x34
    return Ret(c);  // 0071BDCC ret
}

// BroLvl_mons1_ScrIface_Alloc_CreateThread_Mons1_event1_skid_dirt (00722E40): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("Mons1_event1_skid_dirt"), the script interface's GScr_PlaySound ("Mons1_event1_jeep_horn"), ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, ScrIface_Jump9E8 ("MON_E02L01_DRI_WatchItMac"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_PlaySoundWithNotify, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_WaitTill, ScrIface_Jump9E8 ("MON_E02L02_HAW_WatchWhere"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_PlaySoundWithNotify; in an SEH frame, its script strings released
void BroLvl_mons1_ScrIface_Alloc_CreateThread_Mons1_event1_skid_dirt(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00722E40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00722E46 push 0xFFFFFFFF
    Push(c, 0x363DBBu);  // 00722E48 push 0x363DBB
    Push(c, c.eax);  // 00722E4D push eax
    c.eax = R32(0x921FDCu);  // 00722E4E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 00722E53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00722E5A sub esp, 0x08
    Push(c, c.ebx);  // 00722E5D push ebx
    Push(c, c.ebp);  // 00722E5E push ebp
    Push(c, c.esi);  // 00722E5F push esi
    c.esi = R32(c.eax + 0x9CCu);  // 00722E60 mov esi, [eax+0x9CC]
    Push(c, c.edi);  // 00722E66 push edi
    Push(c, 0x10u);  // 00722E67 push 0x10
    CallAt(c, R32(0x922928u), 0x00722E6F);  // 00722E69 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00722E6F add esp, 0x04
    ua = c.eax;
    c.edi = 0x720B00u;  // 00722E74 mov edi, 0x720B00
    if (ua != 0) {  // 00722E79 jz 0x00722E90
        W32(c.eax, 0x7F4A1Cu);  // 00722E7B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00722E81 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00722E84 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x13u);  // 00722E87 mov dword ptr [eax+0x0C], 0x13
        goto loc_00722E92;  // 00722E8E jmp 0x00722E92
    }
    c.eax = 0u;  // 00722E90 xor eax, eax
loc_00722E92:
    Push(c, 0x0u);  // 00722E92 push 0x00
    Push(c, c.eax);  // 00722E94 push eax
    Push(c, c.esi);  // 00722E95 push esi
    Push(c, 0x0u);  // 00722E96 push 0x00
    Push(c, 0x0u);  // 00722E98 push 0x00
    Push(c, 0x0u);  // 00722E9A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00722EA2);  // 00722E9C call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 00722EA2 mov ecx, [0x00921FDC]
    c.esi = R32(c.ecx + 0x88Cu);  // 00722EA8 mov esi, [ecx+0x88C]
    Push(c, 0x10u);  // 00722EAE push 0x10
    CallAt(c, R32(0x922928u), 0x00722EB6);  // 00722EB0 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00722EB6 add esp, 0x1C
    if (c.eax != 0) {  // 00722EBB jz 0x00722ED2
        W32(c.eax, 0x7F4A1Cu);  // 00722EBD mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00722EC3 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00722EC6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x6u);  // 00722EC9 mov dword ptr [eax+0x0C], 0x06
        goto loc_00722ED4;  // 00722ED0 jmp 0x00722ED4
    }
    c.eax = 0u;  // 00722ED2 xor eax, eax
loc_00722ED4:
    Push(c, 0x0u);  // 00722ED4 push 0x00
    Push(c, c.eax);  // 00722ED6 push eax
    Push(c, c.esi);  // 00722ED7 push esi
    Push(c, 0x0u);  // 00722ED8 push 0x00
    Push(c, 0x0u);  // 00722EDA push 0x00
    Push(c, 0x0u);  // 00722EDC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00722EE4);  // 00722EDE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00722EE4 add esp, 0x18
    Push(c, 0x81B740u);  // 00722EE7 push 0x81B740
    c.ecx = c.esp + 0x14u;  // 00722EEC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00722EF5);  // 00722EF0 call 0x0011EB50
    c.esi = R32(c.esp + 0x28u);  // 00722EF5 mov esi, [esp+0x28]
    Push(c, 0x0u);  // 00722EF9 push 0x00
    Push(c, 0x0u);  // 00722EFB push 0x00
    Push(c, 0x0u);  // 00722EFD push 0x00
    c.edx = c.esp + 0x1Cu;  // 00722EFF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00722F03 push edx
    Push(c, c.esi);  // 00722F04 push esi
    W32(c.esp + 0x34u, 0x0u);  // 00722F05 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221DCu), 0x00722F13);  // 00722F0D call [0x009221DC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00722F13 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00722F16 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00722F19 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebp);  // 00722F1D mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x00722F26);  // 00722F21 call 0x0011D640
    Push(c, 0x81A51Cu);  // 00722F26 push 0x81A51C
    c.ecx = c.esp + 0x14u;  // 00722F2B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00722F34);  // 00722F2F call 0x0011EB50
    Push(c, 0x0u);  // 00722F34 push 0x00
    Push(c, 0x0u);  // 00722F36 push 0x00
    Push(c, 0x0u);  // 00722F38 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00722F3A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00722F3E push eax
    Push(c, c.esi);  // 00722F3F push esi
    W32(c.esp + 0x34u, 0x1u);  // 00722F40 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221DCu), 0x00722F4E);  // 00722F48 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00722F4E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00722F51 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebp);  // 00722F55 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x00722F5E);  // 00722F59 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 00722F5E mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x88Cu);  // 00722F64 mov eax, [ecx+0x88C]
    c.ebx = R32(0x922EC0u);  // 00722F6A mov ebx, [0x00922EC0]
    Push(c, c.eax);  // 00722F70 push eax
    CallAt(c, 0x0011DB20, 0x00722F76);  // 00722F71 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00722F76 add esp, 0x04
    if (c.eax == 0) {  // 00722F7B jnz 0x00722F82
        c.eax = 0x922E94u;  // 00722F7D mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00722F82 push 0x2D315AF3
    c.ecx = c.eax;  // 00722F87 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00722F8E);  // 00722F89 call 0x0045CD50
    c.esi = c.eax;  // 00722F8E mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00722F90 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00722F95 jnbe 0x00722FA2
        Push(c, 0x4u);  // 00722F97 push 0x04
        Push(c, 0x1u);  // 00722F99 push 0x01
        c.ecx = c.esi;  // 00722F9B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00722FA2);  // 00722F9D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00722FA2 mov esi, [esi]
    c.edi = R32(0x921FDCu);  // 00722FA4 mov edi, [0x00921FDC]
    c.esi = R32(c.esi);  // 00722FAA mov esi, [esi]
    Push(c, 0x18u);  // 00722FAC push 0x18
    c.edi = c.edi + 0x88Cu;  // 00722FAE add edi, 0x88C
    CallAt(c, R32(0x922928u), 0x00722FBA);  // 00722FB4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00722FBA add esp, 0x04
    if (c.eax != 0) {  // 00722FBF jz 0x00722FE2
        W32(c.eax, 0x7FFBE4u);  // 00722FC1 mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 00722FC7 mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 00722FCE mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00722FD1 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00722FD3 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x3Fu);  // 00722FD6 mov dword ptr [eax+0x10], 0x3F
        W32(c.eax + 0x14u, c.ebx);  // 00722FDD mov [eax+0x14], ebx
        goto loc_00722FE4;  // 00722FE0 jmp 0x00722FE4
    }
    c.eax = 0u;  // 00722FE2 xor eax, eax
loc_00722FE4:
    Push(c, 0x0u);  // 00722FE4 push 0x00
    Push(c, c.eax);  // 00722FE6 push eax
    Push(c, c.esi);  // 00722FE7 push esi
    Push(c, 0x0u);  // 00722FE8 push 0x00
    Push(c, 0x0u);  // 00722FEA push 0x00
    Push(c, 0x0u);  // 00722FEC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00722FF4);  // 00722FEE call [0x0092216C]
    Push(c, 0x3F800000u);  // 00722FF4 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00722FFE);  // 00722FF9 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00722FFE add esp, 0x1C
    Push(c, 0x81CB6Cu);  // 00723001 push 0x81CB6C
    c.ecx = c.esp + 0x14u;  // 00723006 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072300F);  // 0072300A call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0072300F mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 00723014 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 0072301A push eax
    W32(c.esp + 0x24u, 0x2u);  // 0072301B mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011DB20, 0x00723028);  // 00723023 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00723028 add esp, 0x04
    if (c.eax == 0) {  // 0072302D jnz 0x00723034
        c.eax = 0x922E94u;  // 0072302F mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00723034 push 0x2D315AF3
    c.ecx = c.eax;  // 00723039 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00723040);  // 0072303B call 0x0045CD50
    c.esi = c.eax;  // 00723040 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00723042 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00723047 jnbe 0x00723054
        Push(c, 0x4u);  // 00723049 push 0x04
        Push(c, 0x1u);  // 0072304B push 0x01
        c.ecx = c.esi;  // 0072304D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00723054);  // 0072304F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00723054 mov esi, [esi]
    c.eax = R32(c.esi);  // 00723056 mov eax, [esi]
    Push(c, 0x0u);  // 00723058 push 0x00
    Push(c, 0xF7458E42u);  // 0072305A push 0xF7458E42
    c.ecx = c.esp + 0x18u;  // 0072305F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00723063 push ecx
    Push(c, c.eax);  // 00723064 push eax
    CallAt(c, R32(0x92220Cu), 0x0072306B);  // 00723065 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072306B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0072306E lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebp);  // 00723072 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0072307B);  // 00723076 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072307B mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 00723081 mov eax, 0xF7458E42
    Push(c, c.eax);  // 00723086 push eax
    c.eax = R32(c.edx + 0x9CCu);  // 00723087 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 0072308D push eax
    CallAt(c, 0x0011DB20, 0x00723093);  // 0072308E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00723093 add esp, 0x04
    if (c.eax == 0) {  // 00723098 jnz 0x0072309F
        c.eax = 0x922E94u;  // 0072309A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0072309F push 0x2D315AF3
    c.ecx = c.eax;  // 007230A4 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007230AB);  // 007230A6 call 0x0045CD50
    c.esi = c.eax;  // 007230AB mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 007230AD mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 007230B2 jnbe 0x007230BF
        Push(c, 0x4u);  // 007230B4 push 0x04
        Push(c, 0x1u);  // 007230B6 push 0x01
        c.ecx = c.esi;  // 007230B8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x007230BF);  // 007230BA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 007230BF mov esi, [esi]
    Push(c, c.ecx);  // 007230C1 push ecx
    c.ecx = R32(c.esi);  // 007230C2 mov ecx, [esi]
    c.eax = c.esp;  // 007230C4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007230C6 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 007230CA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007230D1);  // 007230CC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007230D1 add esp, 0x08
    Push(c, 0x81CB50u);  // 007230D4 push 0x81CB50
    c.ecx = c.esp + 0x18u;  // 007230D9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x007230E2);  // 007230DD call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 007230E2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 007230E8 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 007230EE push eax
    W32(c.esp + 0x24u, 0x3u);  // 007230EF mov dword ptr [esp+0x24], 0x03
    CallAt(c, 0x0011DB20, 0x007230FC);  // 007230F7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007230FC add esp, 0x04
    if (c.eax == 0) {  // 00723101 jnz 0x00723108
        c.eax = 0x922E94u;  // 00723103 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00723108 push 0x2D315AF3
    c.ecx = c.eax;  // 0072310D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00723114);  // 0072310F call 0x0045CD50
    c.esi = c.eax;  // 00723114 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0072311A jnbe 0x00723127
        Push(c, 0x5u);  // 0072311C push 0x05
        Push(c, 0x2u);  // 0072311E push 0x02
        c.ecx = c.esi;  // 00723120 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00723127);  // 00723122 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00723127 mov eax, [esi]
    Push(c, 0x0u);  // 00723129 push 0x00
    c.eax = c.eax + 0x4u;  // 0072312B add eax, 0x04
    c.eax = R32(c.eax);  // 0072312E mov eax, [eax]
    Push(c, 0x0u);  // 00723130 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00723132 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00723136 push ecx
    Push(c, c.eax);  // 00723137 push eax
    CallAt(c, R32(0x92220Cu), 0x0072313E);  // 00723138 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072313E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00723141 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebp);  // 00723145 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0072314E);  // 00723149 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0072314E mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00723152 pop edi
    c.esi = Pop(c);  // 00723153 pop esi
    c.ebp = Pop(c);  // 00723154 pop ebp
    W32(c.fs_base, c.ecx);  // 00723155 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072315C pop ebx
    c.esp = c.esp + 0x14u;  // 0072315D add esp, 0x14
    return Ret(c);  // 00723160 ret
}

// BroLvl_mons1_StartThreadFunctor1_StartThread_ent_ent_PROLOGUE_play_music_BG_Mons_2_DriveMX (00736710): calls Scr_StartThreadFunctor1, Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThread_ent_i_PROLOGUE, Scr_Wait, Scr_StartThreadFunctor1, Scr_StartThread_ent_ent_PROLOGUE, Scr_CallThread_ent_hash_KASSPASS_52D0F0, Scr_HashName ("play_music_BG_Mons_2_DriveMX"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_StartThreadFunctor1, Scr_StartThread_ent_ent_PROLOGUE, Scr_CallThread_ent_hash_KASSPASS_52D0F0, Scr_Wait, Scr_StartThreadFunctor1, Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThread_ent_i_PROLOGUE, Scr_StartThreadFunctor1 (2 times) (notify hashes 0x3F333333, 0x3FC00000, 0x3FB33333)
void BroLvl_mons1_StartThreadFunctor1_StartThread_ent_ent_PROLOGUE_play_music_BG_Mons_2_DriveMX(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00736710 push ecx
    c.eax = R32(0x921FDCu);  // 00736711 mov eax, [0x00921FDC]
    ua = c.eax;
    Push(c, c.esi);  // 00736718 push esi
    Push(c, c.edi);  // 00736719 push edi
    if (ua != 0) {  // 0073671A jz 0x00736721
        c.ecx = c.eax + 0x4u;  // 0073671C lea ecx, [eax+0x04]
        goto loc_00736723;  // 0073671F jmp 0x00736723
    }
    c.ecx = 0u;  // 00736721 xor ecx, ecx
loc_00736723:
    Push(c, c.ecx);  // 00736723 push ecx
    c.ecx = R32(c.ecx);  // 00736724 mov ecx, [ecx]
    c.eax = c.esp;  // 00736726 mov eax, esp
    Push(c, 0x725F60u);  // 00736728 push 0x725F60
    Push(c, 0x0u);  // 0073672D push 0x00
    Push(c, 0x0u);  // 0073672F push 0x00
    Push(c, 0x0u);  // 00736731 push 0x00
    Push(c, 0x0u);  // 00736733 push 0x00
    W32(c.eax, c.ecx);  // 00736735 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0073673C);  // 00736737 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0073673C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00736741 add esp, 0x18
    if (c.eax != 0) {  // 00736746 jz 0x0073674D
        c.ecx = c.eax + 0x4u;  // 00736748 lea ecx, [eax+0x04]
        goto loc_0073674F;  // 0073674B jmp 0x0073674F
    }
    c.ecx = 0u;  // 0073674D xor ecx, ecx
loc_0073674F:
    c.edx = R32(c.ecx);  // 0073674F mov edx, [ecx]
    c.eax = c.eax + 0xA3Cu;  // 00736751 add eax, 0xA3C
    Push(c, c.eax);  // 00736756 push eax
    Push(c, c.ecx);  // 00736757 push ecx
    c.eax = c.esp;  // 00736758 mov eax, esp
    Push(c, 0x735460u);  // 0073675A push 0x735460
    Push(c, 0x0u);  // 0073675F push 0x00
    Push(c, 0x0u);  // 00736761 push 0x00
    Push(c, 0x0u);  // 00736763 push 0x00
    Push(c, 0x0u);  // 00736765 push 0x00
    W32(c.eax, c.edx);  // 00736767 mov [eax], edx
    CallAt(c, 0x0045A6D0, 0x0073676E);  // 00736769 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0073676E add esp, 0x1C
    c.eax = c.esp + 0x8u;  // 00736771 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00736775 push eax
    Push(c, c.ecx);  // 00736776 push ecx
    c.ecx = R32(0x921FDCu);  // 00736777 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA3Cu);  // 0073677D mov edx, [ecx+0xA3C]
    c.eax = c.esp;  // 00736783 mov eax, esp
    Push(c, 0x720B00u);  // 00736785 push 0x720B00
    Push(c, 0x0u);  // 0073678A push 0x00
    Push(c, 0x0u);  // 0073678C push 0x00
    Push(c, 0x0u);  // 0073678E push 0x00
    c.edi = 0x11u;  // 00736790 mov edi, 0x11
    Push(c, 0x0u);  // 00736795 push 0x00
    W32(c.esp + 0x24u, c.edi);  // 00736797 mov [esp+0x24], edi
    W32(c.eax, c.edx);  // 0073679B mov [eax], edx
    CallAt(c, 0x0045A680, 0x007367A2);  // 0073679D call 0x0045A680
    Push(c, 0x3F333333u);  // 007367A2 push 0x3F333333
    CallAt(c, 0x0011E4F0, 0x007367AC);  // 007367A7 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 007367AC mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA3Cu);  // 007367B2 mov edx, [ecx+0xA3C]
    c.esp = c.esp + 0x1Cu;  // 007367B8 add esp, 0x1C
    c.eax = c.esp;  // 007367BB mov eax, esp
    Push(c, 0x719980u);  // 007367BD push 0x719980
    Push(c, 0x0u);  // 007367C2 push 0x00
    Push(c, 0x0u);  // 007367C4 push 0x00
    Push(c, 0x0u);  // 007367C6 push 0x00
    Push(c, 0x0u);  // 007367C8 push 0x00
    W32(c.eax, c.edx);  // 007367CA mov [eax], edx
    CallAt(c, 0x0011A910, 0x007367D1);  // 007367CC call 0x0011A910
    c.eax = R32(0x921FDCu);  // 007367D1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007367D6 add esp, 0x18
    if (c.eax != 0) {  // 007367DB jz 0x007367E2
        c.ecx = c.eax + 0x4u;  // 007367DD lea ecx, [eax+0x04]
        goto loc_007367E4;  // 007367E0 jmp 0x007367E4
    }
    c.ecx = 0u;  // 007367E2 xor ecx, ecx
loc_007367E4:
    c.eax = c.eax + 0x9CCu;  // 007367E4 add eax, 0x9CC
    Push(c, c.eax);  // 007367E9 push eax
    Push(c, c.ecx);  // 007367EA push ecx
    c.ecx = R32(c.ecx);  // 007367EB mov ecx, [ecx]
    c.eax = c.esp;  // 007367ED mov eax, esp
    Push(c, 0x735460u);  // 007367EF push 0x735460
    Push(c, 0x0u);  // 007367F4 push 0x00
    Push(c, 0x0u);  // 007367F6 push 0x00
    Push(c, 0x0u);  // 007367F8 push 0x00
    Push(c, 0x0u);  // 007367FA push 0x00
    W32(c.eax, c.ecx);  // 007367FC mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x00736803);  // 007367FE call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 00736803 add esp, 0x1C
    c.edx = c.esp + 0x8u;  // 00736806 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0073680A push edx
    Push(c, c.ecx);  // 0073680B push ecx
    c.ecx = R32(0x921FDCu);  // 0073680C mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9CCu);  // 00736812 mov edx, [ecx+0x9CC]
    c.eax = c.esp;  // 00736818 mov eax, esp
    Push(c, 0x720B00u);  // 0073681A push 0x720B00
    Push(c, 0x0u);  // 0073681F push 0x00
    Push(c, 0x0u);  // 00736821 push 0x00
    Push(c, 0x0u);  // 00736823 push 0x00
    Push(c, 0x0u);  // 00736825 push 0x00
    W32(c.esp + 0x24u, c.edi);  // 00736827 mov [esp+0x24], edi
    W32(c.eax, c.edx);  // 0073682B mov [eax], edx
    CallAt(c, 0x0052D0F0, 0x00736832);  // 0073682D call 0x0052D0F0
    c.eax = R32(0x921FDCu);  // 00736832 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 00736837 add esp, 0x1C
    if (c.eax != 0) {  // 0073683C jz 0x00736843
        c.esi = c.eax + 0x4u;  // 0073683E lea esi, [eax+0x04]
        goto loc_00736845;  // 00736841 jmp 0x00736845
    }
    c.esi = 0u;  // 00736843 xor esi, esi
loc_00736845:
    c.eax = c.esp + 0x8u;  // 00736845 lea eax, [esp+0x08]
    Push(c, 0x81BB64u);  // 00736849 push 0x81BB64
    Push(c, c.eax);  // 0073684E push eax
    CallAt(c, 0x0011D890, 0x00736854);  // 0073684F call 0x0011D890
    c.eax = R32(c.eax);  // 00736854 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00736856 mov ecx, [esi]
    Push(c, c.eax);  // 00736858 push eax
    Push(c, c.ecx);  // 00736859 push ecx
    CallAt(c, R32(0x9221A4u), 0x00736860);  // 0073685A call [0x009221A4]
    Push(c, 0x3FC00000u);  // 00736860 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0073686A);  // 00736865 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 0073686A mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9CCu);  // 00736870 mov edx, [ecx+0x9CC]
    c.esp = c.esp + 0x10u;  // 00736876 add esp, 0x10
    c.eax = c.esp;  // 00736879 mov eax, esp
    Push(c, 0x719980u);  // 0073687B push 0x719980
    Push(c, 0x0u);  // 00736880 push 0x00
    Push(c, 0x0u);  // 00736882 push 0x00
    Push(c, 0x0u);  // 00736884 push 0x00
    Push(c, 0x0u);  // 00736886 push 0x00
    W32(c.eax, c.edx);  // 00736888 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0073688F);  // 0073688A call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0073688F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00736894 add esp, 0x18
    if (c.eax != 0) {  // 00736899 jz 0x007368A0
        c.ecx = c.eax + 0x4u;  // 0073689B lea ecx, [eax+0x04]
        goto loc_007368A2;  // 0073689E jmp 0x007368A2
    }
    c.ecx = 0u;  // 007368A0 xor ecx, ecx
loc_007368A2:
    c.eax = c.eax + 0x88Cu;  // 007368A2 add eax, 0x88C
    Push(c, c.eax);  // 007368A7 push eax
    Push(c, c.ecx);  // 007368A8 push ecx
    c.ecx = R32(c.ecx);  // 007368A9 mov ecx, [ecx]
    c.eax = c.esp;  // 007368AB mov eax, esp
    Push(c, 0x735460u);  // 007368AD push 0x735460
    Push(c, 0x0u);  // 007368B2 push 0x00
    Push(c, 0x0u);  // 007368B4 push 0x00
    Push(c, 0x0u);  // 007368B6 push 0x00
    Push(c, 0x0u);  // 007368B8 push 0x00
    W32(c.eax, c.ecx);  // 007368BA mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x007368C1);  // 007368BC call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 007368C1 add esp, 0x1C
    c.edx = c.esp + 0x8u;  // 007368C4 lea edx, [esp+0x08]
    Push(c, c.edx);  // 007368C8 push edx
    Push(c, c.ecx);  // 007368C9 push ecx
    c.ecx = R32(0x921FDCu);  // 007368CA mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x88Cu);  // 007368D0 mov edx, [ecx+0x88C]
    c.eax = c.esp;  // 007368D6 mov eax, esp
    Push(c, 0x720B00u);  // 007368D8 push 0x720B00
    Push(c, 0x0u);  // 007368DD push 0x00
    Push(c, 0x0u);  // 007368DF push 0x00
    Push(c, 0x0u);  // 007368E1 push 0x00
    Push(c, 0x0u);  // 007368E3 push 0x00
    W32(c.esp + 0x24u, c.edi);  // 007368E5 mov [esp+0x24], edi
    W32(c.eax, c.edx);  // 007368E9 mov [eax], edx
    CallAt(c, 0x0052D0F0, 0x007368F0);  // 007368EB call 0x0052D0F0
    Push(c, 0x3FB33333u);  // 007368F0 push 0x3FB33333
    CallAt(c, 0x0011E4F0, 0x007368FA);  // 007368F5 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 007368FA mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x88Cu);  // 00736900 mov edx, [ecx+0x88C]
    c.esp = c.esp + 0x1Cu;  // 00736906 add esp, 0x1C
    c.eax = c.esp;  // 00736909 mov eax, esp
    Push(c, 0x719980u);  // 0073690B push 0x719980
    Push(c, 0x0u);  // 00736910 push 0x00
    Push(c, 0x0u);  // 00736912 push 0x00
    Push(c, 0x0u);  // 00736914 push 0x00
    Push(c, 0x0u);  // 00736916 push 0x00
    W32(c.eax, c.edx);  // 00736918 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0073691F);  // 0073691A call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0073691F mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA8Cu);  // 00736924 mov ecx, [eax+0xA8C]
    Push(c, c.ecx);  // 0073692A push ecx
    CallAt(c, R32(0x922214u), 0x00736931);  // 0073692B call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 00736931 add esp, 0x1C
    if (c.eax == 0) goto loc_007369C2;  // 00736936 jz 0x007369C2
    c.eax = R32(0x921FDCu);  // 0073693C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00736943 jz 0x0073694A
        c.ecx = c.eax + 0x4u;  // 00736945 lea ecx, [eax+0x04]
        goto loc_0073694C;  // 00736948 jmp 0x0073694C
    }
    c.ecx = 0u;  // 0073694A xor ecx, ecx
loc_0073694C:
    c.edx = R32(c.ecx);  // 0073694C mov edx, [ecx]
    c.eax = c.eax + 0xA8Cu;  // 0073694E add eax, 0xA8C
    Push(c, c.eax);  // 00736953 push eax
    Push(c, c.ecx);  // 00736954 push ecx
    c.eax = c.esp;  // 00736955 mov eax, esp
    Push(c, 0x735460u);  // 00736957 push 0x735460
    Push(c, 0x0u);  // 0073695C push 0x00
    Push(c, 0x0u);  // 0073695E push 0x00
    Push(c, 0x0u);  // 00736960 push 0x00
    Push(c, 0x0u);  // 00736962 push 0x00
    W32(c.eax, c.edx);  // 00736964 mov [eax], edx
    CallAt(c, 0x0045A6D0, 0x0073696B);  // 00736966 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0073696B add esp, 0x1C
    c.eax = c.esp + 0x8u;  // 0073696E lea eax, [esp+0x08]
    Push(c, c.eax);  // 00736972 push eax
    Push(c, c.ecx);  // 00736973 push ecx
    c.ecx = R32(0x921FDCu);  // 00736974 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA8Cu);  // 0073697A mov edx, [ecx+0xA8C]
    c.eax = c.esp;  // 00736980 mov eax, esp
    Push(c, 0x720B00u);  // 00736982 push 0x720B00
    Push(c, 0x0u);  // 00736987 push 0x00
    Push(c, 0x0u);  // 00736989 push 0x00
    Push(c, 0x0u);  // 0073698B push 0x00
    Push(c, 0x0u);  // 0073698D push 0x00
    W32(c.esp + 0x24u, c.edi);  // 0073698F mov [esp+0x24], edi
    W32(c.eax, c.edx);  // 00736993 mov [eax], edx
    CallAt(c, 0x0045A680, 0x0073699A);  // 00736995 call 0x0045A680
    c.ecx = R32(0x921FDCu);  // 0073699A mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA8Cu);  // 007369A0 mov edx, [ecx+0xA8C]
    c.esp = c.esp + 0x18u;  // 007369A6 add esp, 0x18
    c.eax = c.esp;  // 007369A9 mov eax, esp
    Push(c, 0x719980u);  // 007369AB push 0x719980
    Push(c, 0x0u);  // 007369B0 push 0x00
    Push(c, 0x0u);  // 007369B2 push 0x00
    Push(c, 0x0u);  // 007369B4 push 0x00
    Push(c, 0x0u);  // 007369B6 push 0x00
    W32(c.eax, c.edx);  // 007369B8 mov [eax], edx
    CallAt(c, 0x0011A910, 0x007369BF);  // 007369BA call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007369BF add esp, 0x18
loc_007369C2:
    c.eax = R32(0x921FDCu);  // 007369C2 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 007369C9 jz 0x007369D0
        c.eax = c.eax + 0x4u;  // 007369CB add eax, 0x04
        goto loc_007369D2;  // 007369CE jmp 0x007369D2
    }
    c.eax = 0u;  // 007369D0 xor eax, eax
loc_007369D2:
    c.eax = R32(c.eax);  // 007369D2 mov eax, [eax]
    Push(c, c.ecx);  // 007369D4 push ecx
    c.ecx = c.esp;  // 007369D5 mov ecx, esp
    Push(c, 0x6EB4F0u);  // 007369D7 push 0x6EB4F0
    Push(c, 0x0u);  // 007369DC push 0x00
    Push(c, 0x0u);  // 007369DE push 0x00
    Push(c, 0x0u);  // 007369E0 push 0x00
    Push(c, 0x0u);  // 007369E2 push 0x00
    W32(c.ecx, c.eax);  // 007369E4 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x007369EB);  // 007369E6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 007369EB add esp, 0x18
    c.edi = Pop(c);  // 007369EE pop edi
    c.esi = Pop(c);  // 007369EF pop esi
    c.ecx = Pop(c);  // 007369F0 pop ecx
    return Ret(c);  // 007369F1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006E9500) { decomp::BroLvl_mons1_IsSet_AA3CDDDE_Default_AA3CDDDE_targetname(ctx); }
DECOMP_FUNC(006ED1D0) { decomp::BroLvl_mons1_RandomBoneHits_6ED1D0(ctx); }
DECOMP_FUNC(006FF5D0) { decomp::BroLvl_mons1_Event11HedgerowBlast(ctx); }
DECOMP_FUNC(00705CD0) { decomp::BroLvl_mons1_ScrIface_Alloc_CreateThread_event11_hill_warpToSpot(ctx); }
DECOMP_FUNC(00719570) { decomp::BroLvl_mons1_EndOn_GetOrigin_script_model(ctx); }
DECOMP_FUNC(0071B000) { decomp::BroLvl_mons1_FenceKickOpen(ctx); }
DECOMP_FUNC(0071B960) { decomp::BroLvl_mons1_Truck1Driver(ctx); }
DECOMP_FUNC(00722E40) { decomp::BroLvl_mons1_ScrIface_Alloc_CreateThread_Mons1_event1_skid_dirt(ctx); }
DECOMP_FUNC(00736710) { decomp::BroLvl_mons1_StartThreadFunctor1_StartThread_ent_ent_PROLOGUE_play_music_BG_Mons_2_DriveMX(ctx); }
