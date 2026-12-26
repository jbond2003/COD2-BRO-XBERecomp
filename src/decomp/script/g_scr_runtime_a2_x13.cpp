// script/g_scr_runtime: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// ScrText_Write (002F6670)
// ScrText_Write (eax the source, ecx its end; the destination {first block, length} as the argument, popped): the
// bytes from eax to ecx copied into the destination's chain of 0xfc-byte blocks, a dword at a time, blocks taken
// from the pool at 0x95f490 (0x44850, 0x100 bytes) as needed and the ones left over freed (0x44910); the length set
void ScrText_Write(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002F6670 sub esp, 0x08
    Push(c, c.ebx);  // 002F6673 push ebx
    Push(c, c.ebp);  // 002F6674 push ebp
    Push(c, c.esi);  // 002F6675 push esi
    c.esi = R32(c.esp + 0x18u);  // 002F6676 mov esi, [esp+0x18]
    Push(c, c.edi);  // 002F667A push edi
    c.edi = c.eax;  // 002F667B mov edi, eax
    c.eax = R32(c.esi);  // 002F667D mov eax, [esi]
    c.ebx = c.ecx;  // 002F667F mov ebx, ecx
    c.ebx = c.ebx - c.edi;  // 002F6681 sub ebx, edi
    c.ebp = 0u;  // 002F6683 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x14u, c.ebx);  // 002F6687 mov [esp+0x14], ebx
    if (ua != ub) goto loc_002F66AE;  // 002F668B jnz 0x002F66AE
    c.ecx = R32(0x95F490u);  // 002F668D mov ecx, [0x0095F490]
    Push(c, c.ebp);  // 002F6693 push ebp
    Push(c, 0x100u);  // 002F6694 push 0x100
    CallAt(c, 0x00044850, 0x002F669E);  // 002F6699 call 0x00044850
    if (c.eax != c.ebp) {  // 002F66A0 jz 0x002F66AA
        W32(c.eax + 0xFCu, c.ebp);  // 002F66A2 mov [eax+0xFC], ebp
        goto loc_002F66AC;  // 002F66A8 jmp 0x002F66AC
    }
    c.eax = 0u;  // 002F66AA xor eax, eax
loc_002F66AC:
    W32(c.esi, c.eax);  // 002F66AC mov [esi], eax
loc_002F66AE:
    ua = c.ebx; ub = c.ebp;
    c.esi = R32(c.esi);  // 002F66B0 mov esi, [esi]
    W32(c.esp + 0x10u, c.edi);  // 002F66B2 mov [esp+0x10], edi
    if (ua == ub) goto loc_002F6742;  // 002F66B6 jz 0x002F6742
    // 002F66BC lea esp, [esp] (filler)
loc_002F66C0:
    ua = c.ebx; ub = 0xFCu;
    c.edi = c.ebx;  // 002F66C6 mov edi, ebx
    if (int32_t(ua) >= int32_t(ub)) {  // 002F66C8 jl 0x002F66CF
        c.edi = 0xFCu;  // 002F66CA mov edi, 0xFC
    }
    ua = c.edi; ub = c.ebp;
    c.ecx = c.esi;  // 002F66D1 mov ecx, esi
    if (int32_t(ua) <= int32_t(ub)) goto loc_002F66EF;  // 002F66D3 jle 0x002F66EF
    c.edx = R32(c.esp + 0x10u);  // 002F66D5 mov edx, [esp+0x10]
    c.eax = c.edi - 0x1u;  // 002F66D9 lea eax, [edi-0x01]
    c.eax = c.eax >> 2u;  // 002F66DC shr eax, 0x02
    c.edx = c.edx - c.esi;  // 002F66DF sub edx, esi
    c.eax = c.eax + 1u;  // 002F66E1 inc eax
loc_002F66E2:
    c.ebp = R32(c.edx + c.ecx * 1);  // 002F66E2 mov ebp, [edx+ecx*1]
    W32(c.ecx, c.ebp);  // 002F66E5 mov [ecx], ebp
    c.ecx = c.ecx + 0x4u;  // 002F66E7 add ecx, 0x04
    c.eax = c.eax - 1u;  // 002F66EA dec eax
    if (c.eax != 0) goto loc_002F66E2;  // 002F66EB jnz 0x002F66E2
    c.ebp = 0u;  // 002F66ED xor ebp, ebp
loc_002F66EF:
    c.ecx = R32(c.esp + 0x10u);  // 002F66EF mov ecx, [esp+0x10]
    c.ebx = c.ebx - c.edi;  // 002F66F3 sub ebx, edi
    c.ecx = c.ecx + c.edi;  // 002F66F5 add ecx, edi
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x10u, c.ecx);  // 002F66F9 mov [esp+0x10], ecx
    if (ua == ub) goto loc_002F672C;  // 002F66FD jz 0x002F672C
    if (R32(c.esi + 0xFCu) != c.ebp) goto loc_002F672C;  // 002F6705 jnz 0x002F672C
    c.ecx = R32(0x95F490u);  // 002F6707 mov ecx, [0x0095F490]
    Push(c, c.ebp);  // 002F670D push ebp
    Push(c, 0x100u);  // 002F670E push 0x100
    CallAt(c, 0x00044850, 0x002F6718);  // 002F6713 call 0x00044850
    if (c.eax != c.ebp) {  // 002F671A jz 0x002F6724
        W32(c.eax + 0xFCu, c.ebp);  // 002F671C mov [eax+0xFC], ebp
        goto loc_002F6726;  // 002F6722 jmp 0x002F6726
    }
    c.eax = 0u;  // 002F6724 xor eax, eax
loc_002F6726:
    W32(c.esi + 0xFCu, c.eax);  // 002F6726 mov [esi+0xFC], eax
loc_002F672C:
    ua = c.ebx; ub = c.ebp;
    c.eax = c.esi;  // 002F672E mov eax, esi
    c.esi = R32(c.esi + 0xFCu);  // 002F6730 mov esi, [esi+0xFC]
    if (ua != ub) goto loc_002F66C0;  // 002F6736 jnz 0x002F66C0
    if (c.eax == c.ebp) goto loc_002F6742;  // 002F673A jz 0x002F6742
    W32(c.eax + 0xFCu, c.ebp);  // 002F673C mov [eax+0xFC], ebp
loc_002F6742:
    if (c.esi == c.ebp) goto loc_002F677D;  // 002F6744 jz 0x002F677D
    goto loc_002F6750;  // 002F6746 jmp 0x002F6750
loc_002F6750:
    c.ecx = R32(0x95F490u);  // 002F6750 mov ecx, [0x0095F490]
    c.eax = c.esi;  // 002F6756 mov eax, esi
    c.esi = R32(c.esi + 0xFCu);  // 002F6758 mov esi, [esi+0xFC]
    Push(c, c.eax);  // 002F675E push eax
    CallAt(c, 0x00044910, 0x002F6764);  // 002F675F call 0x00044910
    if (c.esi != c.ebp) goto loc_002F6750;  // 002F6766 jnz 0x002F6750
    c.eax = R32(c.esp + 0x14u);  // 002F6768 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 002F676C mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 002F6770 pop edi
    c.esi = Pop(c);  // 002F6771 pop esi
    c.ebp = Pop(c);  // 002F6772 pop ebp
    W32(c.ecx + 0x4u, c.eax);  // 002F6773 mov [ecx+0x04], eax
    c.ebx = Pop(c);  // 002F6776 pop ebx
    c.esp = c.esp + 0x8u;  // 002F6777 add esp, 0x08
    return Ret(c, 0x4);  // 002F677A ret 0x04
loc_002F677D:
    c.edx = R32(c.esp + 0x14u);  // 002F677D mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x1Cu);  // 002F6781 mov eax, [esp+0x1C]
    c.edi = Pop(c);  // 002F6785 pop edi
    c.esi = Pop(c);  // 002F6786 pop esi
    c.ebp = Pop(c);  // 002F6787 pop ebp
    W32(c.eax + 0x4u, c.edx);  // 002F6788 mov [eax+0x04], edx
    c.ebx = Pop(c);  // 002F678B pop ebx
    c.esp = c.esp + 0x8u;  // 002F678C add esp, 0x08
    return Ret(c, 0x4);  // 002F678F ret 0x04
}

// ScrWait_Construct3 (002FFA60)
// ScrWait_Construct (this, handle; eax the kind, edx the name; ret 8): a wait {vtable 0x831800, kind, handle, name};
// a kind 3 wait on the "death"-like name (0x95fdfc) of a live entity is linked into the entity's script object
// (made from the pool 0x95f570 when it has none) through a node from the pool 0x95f498 (0x2fdf40). Returns this
void ScrWait_Construct3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 002FFA60 mov ecx, [esp+0x08]
    Push(c, c.ebp);  // 002FFA64 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002FFA65 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 002FFA69 push edi
    c.edi = 0u;  // 002FFA6A xor edi, edi
    ua = c.eax; ub = 0x3u;
    W32(c.ebp + 0x4u, c.edi);  // 002FFA6F mov [ebp+0x04], edi
    W32(c.ebp + 0x8u, c.edi);  // 002FFA72 mov [ebp+0x08], edi
    W8(c.ebp + 0xCu, uint8_t(0x0u));  // 002FFA75 mov byte ptr [ebp+0x0C], 0x00
    W32(c.ebp + 0x10u, c.eax);  // 002FFA79 mov [ebp+0x10], eax
    W32(c.ebp, 0x831800u);  // 002FFA7C mov dword ptr [ebp], 0x831800
    W32(c.ebp + 0x14u, c.ecx);  // 002FFA83 mov [ebp+0x14], ecx
    W32(c.ebp + 0x18u, c.edx);  // 002FFA86 mov [ebp+0x18], edx
    W32(c.ebp + 0x1Cu, c.edi);  // 002FFA89 mov [ebp+0x1C], edi
    if (ua != ub) goto loc_002FFB48;  // 002FFA8C jnz 0x002FFB48
    if (c.edx != R32(0x95FDFCu)) goto loc_002FFB48;  // 002FFA98 jnz 0x002FFB48
    c.eax = c.ecx;  // 002FFA9E mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFAA0 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FFB48;  // 002FFAAA jnl 0x002FFB48
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFAB0 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFAB7 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFB48;  // 002FFABC jnz 0x002FFB48
    Push(c, c.esi);  // 002FFAC2 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FFAC3 mov esi, [eax*8+0x97A968]
    if (c.esi == c.edi) goto loc_002FFB40;  // 002FFACC jz 0x002FFB40
    Push(c, c.ebx);  // 002FFACE push ebx
    c.ebx = R32(c.esi + 0x230u);  // 002FFACF mov ebx, [esi+0x230]
    if (c.ebx != c.edi) goto loc_002FFAFE;  // 002FFAD7 jnz 0x002FFAFE
    c.ecx = R32(0x95F570u);  // 002FFAD9 mov ecx, [0x0095F570]
    Push(c, c.edi);  // 002FFADF push edi
    Push(c, 0x2Cu);  // 002FFAE0 push 0x2C
    CallAt(c, 0x00044850, 0x002FFAE7);  // 002FFAE2 call 0x00044850
    if (c.eax != c.edi) {  // 002FFAE9 jz 0x002FFAF6
        c.ecx = c.esi;  // 002FFAEB mov ecx, esi
        CallAt(c, 0x002980F0, 0x002FFAF2);  // 002FFAED call 0x002980F0
        c.ebx = c.eax;  // 002FFAF2 mov ebx, eax
        goto loc_002FFAF8;  // 002FFAF4 jmp 0x002FFAF8
    }
    c.ebx = 0u;  // 002FFAF6 xor ebx, ebx
loc_002FFAF8:
    W32(c.esi + 0x230u, c.ebx);  // 002FFAF8 mov [esi+0x230], ebx
loc_002FFAFE:
    c.ecx = R32(0x95F498u);  // 002FFAFE mov ecx, [0x0095F498]
    Push(c, c.edi);  // 002FFB04 push edi
    Push(c, 0xCu);  // 002FFB05 push 0x0C
    CallAt(c, 0x00044850, 0x002FFB0C);  // 002FFB07 call 0x00044850
    if (c.eax != c.edi) {  // 002FFB0E jz 0x002FFB1F
        c.edi = R32(0x8DDA2Cu);  // 002FFB10 mov edi, [0x008DDA2C]
        c.esi = c.eax;  // 002FFB16 mov esi, eax
        CallAt(c, 0x002FDF40, 0x002FFB1D);  // 002FFB18 call 0x002FDF40
        goto loc_002FFB21;  // 002FFB1D jmp 0x002FFB21
    }
    c.eax = 0u;  // 002FFB1F xor eax, eax
loc_002FFB21:
    W32(c.ebp + 0x1Cu, c.eax);  // 002FFB21 mov [ebp+0x1C], eax
    c.ecx = c.ebx + 0x24u;  // 002FFB24 lea ecx, [ebx+0x24]
    W32(c.eax, c.ecx);  // 002FFB27 mov [eax], ecx
    c.ecx = R32(c.ebx + 0x28u);  // 002FFB29 mov ecx, [ebx+0x28]
    W32(c.eax + 0x4u, c.ecx);  // 002FFB2C mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 002FFB2F mov [ecx], eax
    W32(c.ebx + 0x28u, c.eax);  // 002FFB31 mov [ebx+0x28], eax
    W32(c.ebx + 0x1Cu, R32(c.ebx + 0x1Cu) + 1u);  // 002FFB34 inc [ebx+0x1C]
    c.ebx = Pop(c);  // 002FFB37 pop ebx
    c.esi = Pop(c);  // 002FFB38 pop esi
    c.edi = Pop(c);  // 002FFB39 pop edi
    c.eax = c.ebp;  // 002FFB3A mov eax, ebp
    c.ebp = Pop(c);  // 002FFB3C pop ebp
    return Ret(c, 0x8);  // 002FFB3D ret 0x08
loc_002FFB40:
    c.esi = Pop(c);  // 002FFB40 pop esi
    c.edi = Pop(c);  // 002FFB41 pop edi
    c.eax = c.ebp;  // 002FFB42 mov eax, ebp
    c.ebp = Pop(c);  // 002FFB44 pop ebp
    return Ret(c, 0x8);  // 002FFB45 ret 0x08
loc_002FFB48:
    c.edi = Pop(c);  // 002FFB48 pop edi
    c.eax = c.ebp;  // 002FFB49 mov eax, ebp
    c.ebp = Pop(c);  // 002FFB4B pop ebp
    return Ret(c, 0x8);  // 002FFB4C ret 0x08
}

// Scr_ClearObjective (003005A0)
// Scr_ClearObjective (index's address, name's address): the objective slot (0x7c bytes at 0x94ccb8) cleared; a
// name (the string's text, +6) that is not empty is looked up (0x2c39a0, ebx 0x40) and the result kept in +0x38
void Scr_ClearObjective(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 003005A0 mov eax, [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 003005A4 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x8u);  // 003005A7 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 003005AB push esi
    c.esi = R32(c.eax);  // 003005AC mov esi, [eax]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x7Cu));  // 003005AE imul esi, esi, 0x7C
    c.eax = 0u;  // 003005B1 xor eax, eax
    W32(c.esi + 0x94CCB8u, c.eax);  // 003005B3 mov [esi+0x94CCB8], eax
    W32(c.esi + 0x94CCBCu, c.eax);  // 003005B9 mov [esi+0x94CCBC], eax
    W32(c.esi + 0x94CCC0u, c.eax);  // 003005BF mov [esi+0x94CCC0], eax
    W32(c.esi + 0x94CCC4u, c.eax);  // 003005C5 mov [esi+0x94CCC4], eax
    W32(c.esi + 0x94CCC8u, c.eax);  // 003005CB mov [esi+0x94CCC8], eax
    W32(c.esi + 0x94CCCCu, c.eax);  // 003005D1 mov [esi+0x94CCCC], eax
    W32(c.esi + 0x94CCD0u, c.eax);  // 003005D7 mov [esi+0x94CCD0], eax
    W32(c.esi + 0x94CCE4u, c.eax);  // 003005DD mov [esi+0x94CCE4], eax
    W32(c.esi + 0x94CCE8u, c.eax);  // 003005E3 mov [esi+0x94CCE8], eax
    W32(c.esi + 0x94CCECu, c.xmm[0].u[0]);  // 003005E9 movss [esi+0x94CCEC], xmm0
    W32(c.esi + 0x94CCF0u, c.eax);  // 003005F1 mov [esi+0x94CCF0], eax
    c.ecx = R32(c.ecx);  // 003005F7 mov ecx, [ecx]
    if (c.ecx != c.eax) {  // 003005FB jz 0x00300602
        c.ecx = c.ecx + 0x6u;  // 003005FD add ecx, 0x06
        goto loc_00300604;  // 00300600 jmp 0x00300604
    }
    c.ecx = 0u;  // 00300602 xor ecx, ecx
loc_00300604:
    if (uint32_t(R8(c.ecx)) != (c.eax & 0xFF)) {  // 00300606 jz 0x00300624
        Push(c, c.ebx);  // 00300608 push ebx
        Push(c, 0x832888u);  // 00300609 push 0x832888
        Push(c, 0x1u);  // 0030060E push 0x01
        Push(c, 0x293u);  // 00300610 push 0x293
        Push(c, c.ecx);  // 00300615 push ecx
        c.ebx = 0x40u;  // 00300616 mov ebx, 0x40
        CallAt(c, 0x002C39A0, 0x00300620);  // 0030061B call 0x002C39A0
        c.esp = c.esp + 0x10u;  // 00300620 add esp, 0x10
        c.ebx = Pop(c);  // 00300623 pop ebx
    }
    W32(c.esi + 0x94CCF0u, c.eax);  // 00300624 mov [esi+0x94CCF0], eax
    c.esi = Pop(c);  // 0030062A pop esi
    return Ret(c);  // 0030062B ret
}

// Scr_EntityAddNotify (003007B0)
// Scr_EntityAddNotify (handle, name): a live handle's entity gets a notify of that name (a 0x20-byte node from the
// pool at 0x95f494, made by 0x2ffa60) at the end of the current thread's (0x8dda2c) list (+0x20, count +0x18),
// unless 0x2fc3c0 finds it there already; the thread is first brought up to date (0x42460) when its +0x14 is the
// frame's (0x95f49c +0x898)
void Scr_EntityAddNotify(X86Context& c) {
    Push(c, c.ebx);  // 003007B0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 003007B1 mov ebx, [esp+0x08]
    c.eax = c.ebx;  // 003007B5 mov eax, ebx
    c.eax = c.eax & 0xFFFu;  // 003007B7 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030084E;  // 003007C1 jnl 0x0030084E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003007C7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ebx;  // 003007CE mov ecx, ebx
    c.ecx = c.ecx >> 12u;  // 003007D0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030084E;  // 003007D5 jnz 0x0030084E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003007D7 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030084E;  // 003007E0 jz 0x0030084E
    c.edx = R32(0x95F49Cu);  // 003007E2 mov edx, [0x0095F49C]
    c.ecx = R32(c.edx + 0x898u);  // 003007E8 mov ecx, [edx+0x898]
    Push(c, c.edi);  // 003007EE push edi
    c.edi = R32(0x8DDA2Cu);  // 003007EF mov edi, [0x008DDA2C]
    c.eax = R32(c.edi + 0x14u);  // 003007F5 mov eax, [edi+0x14]
    if (c.eax == c.ecx) {  // 003007FA jnz 0x00300801
        CallAt(c, 0x00042460, 0x00300801);  // 003007FC call 0x00042460
    }
    Push(c, c.esi);  // 00300801 push esi
    c.esi = R32(c.esp + 0x14u);  // 00300802 mov esi, [esp+0x14]
    c.edx = c.edi;  // 00300806 mov edx, edi
    CallAt(c, 0x002FC3C0, 0x0030080D);  // 00300808 call 0x002FC3C0
    if ((c.eax & 0xFF) != 0) goto loc_0030084C;  // 0030080F jnz 0x0030084C
    c.ecx = R32(0x95F494u);  // 00300811 mov ecx, [0x0095F494]
    Push(c, 0x0u);  // 00300817 push 0x00
    Push(c, 0x20u);  // 00300819 push 0x20
    CallAt(c, 0x00044850, 0x00300820);  // 0030081B call 0x00044850
    if (c.eax != 0) {  // 00300822 jz 0x00300834
        Push(c, c.ebx);  // 00300824 push ebx
        Push(c, c.eax);  // 00300825 push eax
        c.eax = 0x3u;  // 00300826 mov eax, 0x03
        c.edx = c.esi;  // 0030082B mov edx, esi
        CallAt(c, 0x002FFA60, 0x00300832);  // 0030082D call 0x002FFA60
        goto loc_00300836;  // 00300832 jmp 0x00300836
    }
    c.eax = 0u;  // 00300834 xor eax, eax
loc_00300836:
    c.eax = c.eax + 0x4u;  // 00300836 add eax, 0x04
    c.ecx = c.edi + 0x20u;  // 00300839 lea ecx, [edi+0x20]
    W32(c.eax, c.ecx);  // 0030083C mov [eax], ecx
    c.ecx = R32(c.edi + 0x24u);  // 0030083E mov ecx, [edi+0x24]
    W32(c.eax + 0x4u, c.ecx);  // 00300841 mov [eax+0x04], ecx
    W32(c.ecx, c.eax);  // 00300844 mov [ecx], eax
    W32(c.edi + 0x24u, c.eax);  // 00300846 mov [edi+0x24], eax
    W32(c.edi + 0x18u, R32(c.edi + 0x18u) + 1u);  // 00300849 inc [edi+0x18]
loc_0030084C:
    c.esi = Pop(c);  // 0030084C pop esi
    c.edi = Pop(c);  // 0030084D pop edi
loc_0030084E:
    c.ebx = Pop(c);  // 0030084E pop ebx
    return Ret(c);  // 0030084F ret
}

// Scr_PlayAnimBlend (003016F0)
// Scr_PlayAnimBlend (handle, a, b, c, d, e, f, g): the handle's entity's anim player (none: nothing) given the anim
// (0x2cf330: b and c as words, d, e, f, a, 0, g's byte)
void Scr_PlayAnimBlend(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003016F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003016F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003016F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030178E;  // 00301700 jnl 0x0030178E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301706 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030170D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030178E;  // 00301712 jnz 0x0030178E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301714 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0030178E;  // 0030171D jz 0x0030178E
    c.ecx = uint32_t(R8(c.eax));  // 0030171F movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 00301722 sub ecx, 0x0B
    Push(c, c.esi);  // 00301725 push esi
    if (ua == ub) {  // 00301726 jnz 0x00301754
        c.esi = R32(c.eax + 0x240u);  // 00301728 mov esi, [eax+0x240]
        c.eax = R32(c.esi);  // 0030172E mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 00301730 mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 00301738 jnz 0x00301752
            c.ecx = R32(0x987A90u);  // 0030173A mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 00301740 push ecx
            Push(c, c.eax);  // 00301741 push eax
            CallAt(c, 0x002C4A00, 0x00301747);  // 00301742 call 0x002C4A00
            c.edx = R32(c.esi);  // 00301747 mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 00301749 add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 0030174C mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 00301752 mov eax, [esi]
    }
    c.esi = R32(c.eax + 0x254u);  // 00301754 mov esi, [eax+0x254]
    if (c.esi != 0) {  // 0030175C jz 0x0030178D
        c.ecx = uint32_t(R8(c.esp + 0x24u));  // 0030175E movzx ecx, byte ptr [esp+0x24]
        c.edx = R32(c.esp + 0xCu);  // 00301763 mov edx, [esp+0x0C]
        c.eax = R32(c.esp + 0x20u);  // 00301767 mov eax, [esp+0x20]
        Push(c, c.ecx);  // 0030176B push ecx
        c.ecx = R32(c.esp + 0x20u);  // 0030176C mov ecx, [esp+0x20]
        Push(c, 0x0u);  // 00301770 push 0x00
        Push(c, c.edx);  // 00301772 push edx
        c.edx = R32(c.esp + 0x24u);  // 00301773 mov edx, [esp+0x24]
        Push(c, c.eax);  // 00301777 push eax
        c.eax = uint32_t(R16(c.esp + 0x24u));  // 00301778 movzx eax, word ptr [esp+0x24]
        Push(c, c.ecx);  // 0030177D push ecx
        Push(c, c.edx);  // 0030177E push edx
        Push(c, c.eax);  // 0030177F push eax
        c.eax = uint32_t(R16(c.esp + 0x2Cu));  // 00301780 movzx eax, word ptr [esp+0x2C]
        CallAt(c, 0x002CF330, 0x0030178A);  // 00301785 call 0x002CF330
        c.esp = c.esp + 0x1Cu;  // 0030178A add esp, 0x1C
    }
    c.esi = Pop(c);  // 0030178D pop esi
loc_0030178E:
    return Ret(c);  // 0030178E ret
}

// Scr_PlayAnim (00301910)
// Scr_PlayAnim (handle, a, b, c, d, e): the handle's entity's anim player given the anim (0x2cf090: player, b, c, d,
// 0, 0, e's byte; a as a word in eax)
void Scr_PlayAnim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301910 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301914 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301916 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003019A7;  // 00301920 jnl 0x003019A7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301926 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030192D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003019A7;  // 00301932 jnz 0x003019A7
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301934 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003019A7;  // 0030193D jz 0x003019A7
    c.ecx = uint32_t(R8(c.eax));  // 0030193F movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 00301942 sub ecx, 0x0B
    if (ua != ub) {  // 00301945 jz 0x0030194C
        c.ecx = c.ecx - 0x2u;  // 00301947 sub ecx, 0x02
        goto loc_0030197A;  // 0030194A jmp 0x0030197A
    }
    Push(c, c.esi);  // 0030194C push esi
    c.esi = R32(c.eax + 0x240u);  // 0030194D mov esi, [eax+0x240]
    c.eax = R32(c.esi);  // 00301953 mov eax, [esi]
    c.ecx = R32(c.eax + 0x254u);  // 00301955 mov ecx, [eax+0x254]
    if (c.ecx == 0) {  // 0030195D jnz 0x00301977
        c.ecx = R32(0x987A90u);  // 0030195F mov ecx, [0x00987A90]
        Push(c, c.ecx);  // 00301965 push ecx
        Push(c, c.eax);  // 00301966 push eax
        CallAt(c, 0x002C4A00, 0x0030196C);  // 00301967 call 0x002C4A00
        c.edx = R32(c.esi);  // 0030196C mov edx, [esi]
        c.esp = c.esp + 0x8u;  // 0030196E add esp, 0x08
        W32(c.edx + 0x254u, c.eax);  // 00301971 mov [edx+0x254], eax
    }
    c.eax = R32(c.esi);  // 00301977 mov eax, [esi]
    c.esi = Pop(c);  // 00301979 pop esi
loc_0030197A:
    c.edx = uint32_t(R8(c.esp + 0x18u));  // 0030197A movzx edx, byte ptr [esp+0x18]
    c.ecx = R32(c.eax + 0x254u);  // 0030197F mov ecx, [eax+0x254]
    c.eax = R32(c.esp + 0x14u);  // 00301985 mov eax, [esp+0x14]
    Push(c, c.edx);  // 00301989 push edx
    c.edx = R32(c.esp + 0x14u);  // 0030198A mov edx, [esp+0x14]
    Push(c, 0x0u);  // 0030198E push 0x00
    Push(c, 0x0u);  // 00301990 push 0x00
    Push(c, c.eax);  // 00301992 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00301993 mov eax, [esp+0x1C]
    Push(c, c.edx);  // 00301997 push edx
    Push(c, c.eax);  // 00301998 push eax
    c.eax = uint32_t(R16(c.esp + 0x20u));  // 00301999 movzx eax, word ptr [esp+0x20]
    Push(c, c.ecx);  // 0030199E push ecx
    CallAt(c, 0x002CF090, 0x003019A4);  // 0030199F call 0x002CF090
    c.esp = c.esp + 0x1Cu;  // 003019A4 add esp, 0x1C
loc_003019A7:
    return Ret(c);  // 003019A7 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002F6670) { decomp::exact::ScrText_Write(ctx); }
DECOMP_FUNC(002FFA60) { decomp::exact::ScrWait_Construct3(ctx); }
DECOMP_FUNC(003005A0) { decomp::exact::Scr_ClearObjective(ctx); }
DECOMP_FUNC(003007B0) { decomp::exact::Scr_EntityAddNotify(ctx); }
DECOMP_FUNC(003016F0) { decomp::exact::Scr_PlayAnimBlend(ctx); }
DECOMP_FUNC(00301910) { decomp::exact::Scr_PlayAnim(ctx); }
