// ui / fe_setup, agent 1 round 94: the bonus materials menu
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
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

// FE_SetupBonusMaterialsMenu (00327490): (eax the panel) the bonus materials panel put together: its title, the six entries with their texts and stamps, the help bar, the picture, title, number and arrows looked up and their layers and places set
void FE_SetupBonusMaterialsMenu(X86Context& c) {
    Push(c, c.ecx);  // 00327490 push ecx
    Push(c, c.ebx);  // 00327491 push ebx
    Push(c, c.edi);  // 00327492 push edi
    c.edi = c.eax;  // 00327493 mov edi, eax
    Push(c, 0x2u);  // 00327495 push 0x02
    W32(c.esi + 0x34u, c.edi);  // 00327497 mov [esi+0x34], edi
    CallAt(c, 0x00310070, 0x0032749F);  // 0032749A call 0x00310070
    c.eax = R32(c.esi + 0x34u);  // 0032749F mov eax, [esi+0x34]
    Push(c, c.eax);  // 003274A2 push eax
    c.ebx = 0x82BAECu;  // 003274A3 mov ebx, 0x82BAEC
    CallAt(c, 0x003215C0, 0x003274AD);  // 003274A8 call 0x003215C0
    c.edx = R32(c.eax);  // 003274AD mov edx, [eax]
    Push(c, 0x82BAE0u);  // 003274AF push 0x82BAE0
    c.ecx = c.eax;  // 003274B4 mov ecx, eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x003274B9);  // 003274B6 call [edx+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 003274B9 mov eax, [esi+0x34]
    Push(c, c.eax);  // 003274BC push eax
    CallAt(c, 0x003215C0, 0x003274C2);  // 003274BD call 0x003215C0
    c.edx = R32(c.eax);  // 003274C2 mov edx, [eax]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 003274C4 mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 003274C9 mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 003274CE mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 003274D3 mov byte ptr [esp+0x0B], 0xFF
    c.ecx = R32(c.esp + 0x8u);  // 003274D8 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 003274DC push ecx
    c.ecx = c.eax;  // 003274DD mov ecx, eax
    CallAt(c, R32(c.edx + 0x90u), 0x003274E5);  // 003274DF call [edx+0x90]
    c.edx = R32(c.esi + 0x34u);  // 003274E5 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 003274E8 mov edi, [esi]
    Push(c, 0x0u);  // 003274EA push 0x00
    Push(c, c.edx);  // 003274EC push edx
    c.ebx = 0x82BAD8u;  // 003274ED mov ebx, 0x82BAD8
    CallAt(c, 0x003215C0, 0x003274F7);  // 003274F2 call 0x003215C0
    Push(c, c.eax);  // 003274F7 push eax
    Push(c, 0x0u);  // 003274F8 push 0x00
    c.ecx = c.esi;  // 003274FA mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x003274FF);  // 003274FC call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 003274FF mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00327502 mov edi, [esi]
    Push(c, 0x0u);  // 00327504 push 0x00
    Push(c, c.eax);  // 00327506 push eax
    c.ebx = 0x82BAD0u;  // 00327507 mov ebx, 0x82BAD0
    CallAt(c, 0x003215C0, 0x00327511);  // 0032750C call 0x003215C0
    Push(c, c.eax);  // 00327511 push eax
    Push(c, 0x1u);  // 00327512 push 0x01
    c.ecx = c.esi;  // 00327514 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00327519);  // 00327516 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00327519 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032751C mov edi, [esi]
    Push(c, 0x0u);  // 0032751E push 0x00
    Push(c, c.ecx);  // 00327520 push ecx
    c.ebx = 0x82BAC4u;  // 00327521 mov ebx, 0x82BAC4
    CallAt(c, 0x003215C0, 0x0032752B);  // 00327526 call 0x003215C0
    Push(c, c.eax);  // 0032752B push eax
    Push(c, 0x2u);  // 0032752C push 0x02
    c.ecx = c.esi;  // 0032752E mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00327533);  // 00327530 call [edi+0x04]
    c.edx = R32(c.esi + 0x34u);  // 00327533 mov edx, [esi+0x34]
    c.edi = R32(c.esi);  // 00327536 mov edi, [esi]
    Push(c, 0x0u);  // 00327538 push 0x00
    Push(c, c.edx);  // 0032753A push edx
    c.ebx = 0x82BABCu;  // 0032753B mov ebx, 0x82BABC
    CallAt(c, 0x003215C0, 0x00327545);  // 00327540 call 0x003215C0
    Push(c, c.eax);  // 00327545 push eax
    Push(c, 0x3u);  // 00327546 push 0x03
    c.ecx = c.esi;  // 00327548 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0032754D);  // 0032754A call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 0032754D mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00327550 mov edi, [esi]
    Push(c, 0x0u);  // 00327552 push 0x00
    Push(c, c.eax);  // 00327554 push eax
    c.ebx = 0x82BAB0u;  // 00327555 mov ebx, 0x82BAB0
    CallAt(c, 0x003215C0, 0x0032755F);  // 0032755A call 0x003215C0
    Push(c, c.eax);  // 0032755F push eax
    Push(c, 0x4u);  // 00327560 push 0x04
    c.ecx = c.esi;  // 00327562 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00327567);  // 00327564 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00327567 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0032756A mov edi, [esi]
    Push(c, 0x0u);  // 0032756C push 0x00
    Push(c, c.ecx);  // 0032756E push ecx
    c.ebx = 0x82BAA4u;  // 0032756F mov ebx, 0x82BAA4
    CallAt(c, 0x003215C0, 0x00327579);  // 00327574 call 0x003215C0
    Push(c, c.eax);  // 00327579 push eax
    Push(c, 0x5u);  // 0032757A push 0x05
    c.ecx = c.esi;  // 0032757C mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00327581);  // 0032757E call [edi+0x04]
    c.edx = R32(c.esi + 0x4u);  // 00327581 mov edx, [esi+0x04]
    c.ecx = R32(c.edx);  // 00327584 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 00327586 mov eax, [ecx]
    Push(c, 0x82BBECu);  // 00327588 push 0x82BBEC
    CallAt(c, R32(c.eax + 0x30u), 0x00327590);  // 0032758D call [eax+0x30]
    c.ecx = R32(c.esi + 0x4u);  // 00327590 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 00327593 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 00327596 mov edx, [ecx]
    Push(c, 0x82BBDCu);  // 00327598 push 0x82BBDC
    CallAt(c, R32(c.edx + 0x30u), 0x003275A0);  // 0032759D call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 003275A0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 003275A3 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 003275A6 mov edx, [ecx]
    Push(c, 0x82BBC8u);  // 003275A8 push 0x82BBC8
    CallAt(c, R32(c.edx + 0x30u), 0x003275B0);  // 003275AD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 003275B0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 003275B3 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 003275B6 mov edx, [ecx]
    Push(c, 0x82BBB8u);  // 003275B8 push 0x82BBB8
    CallAt(c, R32(c.edx + 0x30u), 0x003275C0);  // 003275BD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 003275C0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 003275C3 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 003275C6 mov edx, [ecx]
    Push(c, 0x82BBA8u);  // 003275C8 push 0x82BBA8
    CallAt(c, R32(c.edx + 0x30u), 0x003275D0);  // 003275CD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 003275D0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 003275D3 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 003275D6 mov edx, [ecx]
    Push(c, 0x82BB9Cu);  // 003275D8 push 0x82BB9C
    CallAt(c, R32(c.edx + 0x30u), 0x003275E0);  // 003275DD call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 003275E0 mov eax, [esi+0x34]
    Push(c, 0x82BA98u);  // 003275E3 push 0x82BA98
    c.edi = c.esi + 0x48u;  // 003275E8 lea edi, [esi+0x48]
    CallAt(c, 0x00321650, 0x003275F0);  // 003275EB call 0x00321650
    W32(c.edi, c.eax);  // 003275F0 mov [edi], eax
    c.eax = R32(c.esi + 0x34u);  // 003275F2 mov eax, [esi+0x34]
    Push(c, 0x82BA88u);  // 003275F5 push 0x82BA88
    CallAt(c, 0x00321650, 0x003275FF);  // 003275FA call 0x00321650
    W32(c.esi + 0x4Cu, c.eax);  // 003275FF mov [esi+0x4C], eax
    c.eax = R32(c.esi + 0x34u);  // 00327602 mov eax, [esi+0x34]
    Push(c, 0x82BA78u);  // 00327605 push 0x82BA78
    CallAt(c, 0x00321650, 0x0032760F);  // 0032760A call 0x00321650
    W32(c.esi + 0x50u, c.eax);  // 0032760F mov [esi+0x50], eax
    c.eax = R32(c.esi + 0x34u);  // 00327612 mov eax, [esi+0x34]
    Push(c, 0x82BA68u);  // 00327615 push 0x82BA68
    CallAt(c, 0x00321650, 0x0032761F);  // 0032761A call 0x00321650
    W32(c.esi + 0x54u, c.eax);  // 0032761F mov [esi+0x54], eax
    c.eax = R32(c.esi + 0x34u);  // 00327622 mov eax, [esi+0x34]
    Push(c, 0x82BA58u);  // 00327625 push 0x82BA58
    CallAt(c, 0x00321650, 0x0032762F);  // 0032762A call 0x00321650
    W32(c.esi + 0x58u, c.eax);  // 0032762F mov [esi+0x58], eax
    c.eax = R32(c.esi + 0x34u);  // 00327632 mov eax, [esi+0x34]
    Push(c, 0x82BA48u);  // 00327635 push 0x82BA48
    CallAt(c, 0x00321650, 0x0032763F);  // 0032763A call 0x00321650
    W32(c.esi + 0x5Cu, c.eax);  // 0032763F mov [esi+0x5C], eax
    c.ebx = 0x6u;  // 00327642 mov ebx, 0x06
loc_00327647:
    c.ecx = R32(c.edi);  // 00327647 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00327649 mov eax, [ecx]
    Push(c, 0x0u);  // 0032764B push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x00327650);  // 0032764D call [eax+0x7C]
    c.edi = c.edi + 0x4u;  // 00327650 add edi, 0x04
    c.ebx = c.ebx - 1u;  // 00327653 dec ebx
    if (c.ebx != 0) goto loc_00327647;  // 00327654 jnz 0x00327647
    c.ecx = R32(c.esi + 0x34u);  // 00327656 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 00327659 push ecx
    c.ebx = 0x82CBD0u;  // 0032765A mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x00327664);  // 0032765F call 0x003215C0
    Push(c, 0x98u);  // 00327664 push 0x98
    c.edi = c.eax;  // 00327669 mov edi, eax
    CallAt(c, 0x00042C10, 0x00327670);  // 0032766B call 0x00042C10
    c.ebx = c.eax;  // 00327670 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00327672 add esp, 0x04
    if (c.ebx != 0) {  // 00327677 jz 0x003276D0
        c.edx = R32(c.edi);  // 00327679 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 0032767B lea eax, [esp+0x08]
        Push(c, c.eax);  // 0032767F push eax
        c.ecx = c.edi;  // 00327680 mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00327688);  // 00327682 call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00327688 mov ecx, [eax]
        c.edx = R32(c.edi);  // 0032768A mov edx, [edi]
        Push(c, c.ecx);  // 0032768C push ecx
        c.ecx = c.edi;  // 0032768D mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00327695);  // 0032768F call [edx+0xA4]
        c.eax = R32(c.edi);  // 00327695 mov eax, [edi]
        Push(c, c.ecx);  // 00327697 push ecx
        FstpF(c, c.esp);  // 00327698 fstp [esp]
        Push(c, 0x0u);  // 0032769B push 0x00
        Push(c, 0x0u);  // 0032769D push 0x00
        c.ecx = c.edi;  // 0032769F mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x003276A7);  // 003276A1 call [eax+0xCC]
        c.edx = R32(c.edi);  // 003276A7 mov edx, [edi]
        Push(c, c.ecx);  // 003276A9 push ecx
        c.ecx = c.edi;  // 003276AA mov ecx, edi
        FstpF(c, c.esp);  // 003276AC fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x003276B5);  // 003276AF call [edx+0xC8]
        c.eax = R32(c.edi);  // 003276B5 mov eax, [edi]
        Push(c, c.ecx);  // 003276B7 push ecx
        c.ecx = c.edi;  // 003276B8 mov ecx, edi
        FstpF(c, c.esp);  // 003276BA fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x003276C3);  // 003276BD call [eax+0xB0]
        Push(c, c.eax);  // 003276C3 push eax
        Push(c, c.ebx);  // 003276C4 push ebx
        c.ecx = 0u;  // 003276C5 xor ecx, ecx
        c.edx = 0u;  // 003276C7 xor edx, edx
        CallAt(c, 0x00320690, 0x003276CE);  // 003276C9 call 0x00320690
        goto loc_003276D2;  // 003276CE jmp 0x003276D2
    }
    c.eax = 0u;  // 003276D0 xor eax, eax
loc_003276D2:
    W32(c.esi + 0x38u, c.eax);  // 003276D2 mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 003276D5 mov edx, [eax]
    Push(c, 0x1u);  // 003276D7 push 0x01
    c.ecx = c.eax;  // 003276D9 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003276E1);  // 003276DB call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 003276E1 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 003276E4 mov eax, [ecx]
    Push(c, 0x82BB64u);  // 003276E6 push 0x82BB64
    CallAt(c, R32(c.eax + 0x6Cu), 0x003276EE);  // 003276EB call [eax+0x6C]
    c.eax = R32(c.esi + 0x34u);  // 003276EE mov eax, [esi+0x34]
    Push(c, 0x82BA40u);  // 003276F1 push 0x82BA40
    CallAt(c, 0x00321650, 0x003276FB);  // 003276F6 call 0x00321650
    c.edi = c.eax;  // 003276FB mov edi, eax
    c.edx = R32(c.edi);  // 003276FD mov edx, [edi]
    c.ecx = c.edi;  // 003276FF mov ecx, edi
    CallAt(c, R32(c.edx + 0xB0u), 0x00327707);  // 00327701 call [edx+0xB0]
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00327707 fadd [0x0083EB90]
    CallAt(c, 0x001F0BF4, 0x00327712);  // 0032770D call 0x001F0BF4
    W32(c.esp + 0x8u, c.eax);  // 00327712 mov [esp+0x08], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00327716 fild [esp+0x08]
    W32(c.esi + 0xF8u, c.eax);  // 0032771A mov [esi+0xF8], eax
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00327720 fmul [0x0083ECB0]
    CallAt(c, 0x001F0BF4, 0x0032772B);  // 00327726 call 0x001F0BF4
    W32(c.esi + 0xFCu, c.eax);  // 0032772B mov [esi+0xFC], eax
    c.eax = R32(c.edi);  // 00327731 mov eax, [edi]
    c.ecx = c.edi;  // 00327733 mov ecx, edi
    CallAt(c, R32(c.eax + 0x9Cu), 0x0032773B);  // 00327735 call [eax+0x9C]
    { uint32_t ea = (uint32_t)(c.esi + 0xF8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032773B fild [esi+0xF8]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00327741 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 00327747 fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x0032774E);  // 00327749 call 0x001F0BF4
    W32(c.esi + 0x100u, c.eax);  // 0032774E mov [esi+0x100], eax
    c.edx = R32(c.edi);  // 00327754 mov edx, [edi]
    c.ecx = c.edi;  // 00327756 mov ecx, edi
    CallAt(c, R32(c.edx + 0xA0u), 0x0032775E);  // 00327758 call [edx+0xA0]
    { uint32_t ea = (uint32_t)(c.esi + 0xFCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032775E fild [esi+0xFC]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00327764 fmul [0x0083ECB0]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 0032776A fsubp st1, st0
    CallAt(c, 0x001F0BF4, 0x00327771);  // 0032776C call 0x001F0BF4
    W32(c.esi + 0x104u, c.eax);  // 00327771 mov [esi+0x104], eax
    c.eax = R32(c.edi);  // 00327777 mov eax, [edi]
    Push(c, 0x0u);  // 00327779 push 0x00
    c.ecx = c.edi;  // 0032777B mov ecx, edi
    CallAt(c, R32(c.eax + 0x7Cu), 0x00327780);  // 0032777D call [eax+0x7C]
    c.edi = c.esi + 0x94u;  // 00327780 lea edi, [esi+0x94]
    Push(c, c.edi);  // 00327786 push edi
    CallAt(c, 0x0005DDB0, 0x0032778C);  // 00327787 call 0x0005DDB0
    c.eax = R32(c.esi + 0x104u);  // 0032778C mov eax, [esi+0x104]
    c.edx = R32(c.esi + 0xFCu);  // 00327792 mov edx, [esi+0xFC]
    c.ecx = R32(c.esi + 0x100u);  // 00327798 mov ecx, [esi+0x100]
    c.edx = c.edx + c.eax;  // 0032779E add edx, eax
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 003277A0 cvtsi2ss xmm0, edx
    c.edx = R32(c.esi + 0xF8u);  // 003277A4 mov edx, [esi+0xF8]
    W32(c.esp, c.xmm[0].u[0]);  // 003277AA movss [esp], xmm0
    c.esp = c.esp - 0xCu;  // 003277AF sub esp, 0x0C
    c.edx = c.edx + c.ecx;  // 003277B2 add edx, ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 003277B4 cvtsi2ss xmm0, edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003277B8 movss [esp+0x08], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 003277BE cvtsi2ss xmm0, eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003277C2 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003277C8 cvtsi2ss xmm0, ecx
    W32(c.esp, c.xmm[0].u[0]);  // 003277CC movss [esp], xmm0
    Push(c, c.edi);  // 003277D1 push edi
    CallAt(c, 0x0005DED0, 0x003277D7);  // 003277D2 call 0x0005DED0
    Push(c, 0x0u);  // 003277D7 push 0x00
    Push(c, c.edi);  // 003277D9 push edi
    CallAt(c, 0x0005DF20, 0x003277DF);  // 003277DA call 0x0005DF20
    c.eax = R32(c.esi + 0x34u);  // 003277DF mov eax, [esi+0x34]
    c.esp = c.esp + 0x1Cu;  // 003277E2 add esp, 0x1C
    Push(c, c.eax);  // 003277E5 push eax
    c.ebx = 0x82BA38u;  // 003277E6 mov ebx, 0x82BA38
    CallAt(c, 0x003215C0, 0x003277F0);  // 003277EB call 0x003215C0
    W32(c.esi + 0x70u, c.eax);  // 003277F0 mov [esi+0x70], eax
    c.edx = R32(c.eax);  // 003277F3 mov edx, [eax]
    Push(c, 0x82DFEBu);  // 003277F5 push 0x82DFEB
    c.ecx = c.eax;  // 003277FA mov ecx, eax
    CallAt(c, R32(c.edx + 0x78u), 0x003277FF);  // 003277FC call [edx+0x78]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 003277FF mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 00327804 mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 00327809 mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 0032780E mov byte ptr [esp+0x0B], 0xFF
    c.ecx = R32(c.esi + 0x70u);  // 00327813 mov ecx, [esi+0x70]
    c.edx = R32(c.esp + 0x8u);  // 00327816 mov edx, [esp+0x08]
    c.eax = R32(c.ecx);  // 0032781A mov eax, [ecx]
    Push(c, c.edx);  // 0032781C push edx
    CallAt(c, R32(c.eax + 0x90u), 0x00327823);  // 0032781D call [eax+0x90]
    c.eax = R32(c.esi + 0x34u);  // 00327823 mov eax, [esi+0x34]
    Push(c, c.eax);  // 00327826 push eax
    c.ebx = 0x82BA30u;  // 00327827 mov ebx, 0x82BA30
    CallAt(c, 0x003215C0, 0x00327831);  // 0032782C call 0x003215C0
    W32(c.esi + 0x74u, c.eax);  // 00327831 mov [esi+0x74], eax
    c.edx = R32(c.eax);  // 00327834 mov edx, [eax]
    Push(c, 0x82DFEBu);  // 00327836 push 0x82DFEB
    c.ecx = c.eax;  // 0032783B mov ecx, eax
    CallAt(c, R32(c.edx + 0x78u), 0x00327840);  // 0032783D call [edx+0x78]
    c.ecx = R32(c.esi + 0x74u);  // 00327840 mov ecx, [esi+0x74]
    c.eax = R32(c.ecx);  // 00327843 mov eax, [ecx]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 00327845 mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 0032784A mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t(0x28u));  // 0032784F mov byte ptr [esp+0x0A], 0x28
    W8(c.esp + 0xBu, uint8_t(0xFFu));  // 00327854 mov byte ptr [esp+0x0B], 0xFF
    c.edx = R32(c.esp + 0x8u);  // 00327859 mov edx, [esp+0x08]
    Push(c, c.edx);  // 0032785D push edx
    CallAt(c, R32(c.eax + 0x90u), 0x00327864);  // 0032785E call [eax+0x90]
    c.eax = R32(c.esi + 0x34u);  // 00327864 mov eax, [esi+0x34]
    Push(c, 0x82C150u);  // 00327867 push 0x82C150
    CallAt(c, 0x00321650, 0x00327871);  // 0032786C call 0x00321650
    W32(c.esi + 0x68u, c.eax);  // 00327871 mov [esi+0x68], eax
    c.edx = R32(c.eax);  // 00327874 mov edx, [eax]
    Push(c, 0x0u);  // 00327876 push 0x00
    c.ecx = c.eax;  // 00327878 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0032787D);  // 0032787A call [edx+0x7C]
    c.eax = R32(c.esi + 0x34u);  // 0032787D mov eax, [esi+0x34]
    Push(c, 0x82C130u);  // 00327880 push 0x82C130
    CallAt(c, 0x00321650, 0x0032788A);  // 00327885 call 0x00321650
    W32(c.esi + 0x6Cu, c.eax);  // 0032788A mov [esi+0x6C], eax
    c.edx = R32(c.eax);  // 0032788D mov edx, [eax]
    Push(c, 0x0u);  // 0032788F push 0x00
    c.ecx = c.eax;  // 00327891 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00327896);  // 00327893 call [edx+0x7C]
    c.edi = Pop(c);  // 00327896 pop edi
    W32(c.esi + 0x78u, 0x2u);  // 00327897 mov dword ptr [esi+0x78], 0x02
    c.ebx = Pop(c);  // 0032789E pop ebx
    c.ecx = Pop(c);  // 0032789F pop ecx
    return Ret(c);  // 003278A0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00327490) { decomp::FE_SetupBonusMaterialsMenu(ctx); }
