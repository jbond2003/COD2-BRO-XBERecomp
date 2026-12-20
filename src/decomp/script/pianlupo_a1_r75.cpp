// script / PIANLUPO mission section, agent 1 round 75: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_piano_lupo_WaitTill_604380 (00604380): the texts artillery_dirt; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC, 0x922B90, 0x922558; an SEH frame
void BroLvl_piano_lupo_WaitTill_604380(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00604380 push 0xFFFFFFFF
    Push(c, 0x3530F8u);  // 00604382 push 0x3530F8
    c.eax = R32(c.fs_base);  // 00604387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060438D push eax
    W32(c.fs_base, c.esp);  // 0060438E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00604395 sub esp, 0x10
    c.eax = 0xE2A210CFu;  // 00604398 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0060439D push eax
    Push(c, c.ecx);  // 0060439E push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0060439F mov ecx, [esp+0x28]
    c.eax = c.esp;  // 006043A3 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006043A5 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 006043A9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006043B0);  // 006043AB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006043B0 add esp, 0x08
    Push(c, 0x7F7C7Cu);  // 006043B3 push 0x7F7C7C
    c.ecx = c.esp + 0x24u;  // 006043B8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006043C1);  // 006043BC call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006043C1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 006043C7 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 006043CD push 0x00
    Push(c, 0x0u);  // 006043CF push 0x00
    Push(c, 0x0u);  // 006043D1 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 006043D3 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006043D7 push ecx
    Push(c, c.eax);  // 006043D8 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006043D9 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221DCu), 0x006043E7);  // 006043E1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006043E7 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 006043EA lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006043EE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006043FB);  // 006043F6 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 006043FB xorps xmm0, xmm0
    c.edx = R32(0x921F04u);  // 006043FE mov edx, [0x00921F04]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00604404 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0060440A movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00604410 movss [esp+0x0C], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 00604416 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 0060441C push eax
    CallAt(c, R32(0x922B90u), 0x00604423);  // 0060441D call [0x00922B90]
    c.edx = R32(0x921F04u);  // 00604423 mov edx, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00604429 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0060442C lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00604430 push ecx
    c.eax = c.eax + 0x64u;  // 00604431 add eax, 0x64
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00604434 cvtsi2ss xmm0, eax
    c.eax = R32(c.edx + 0x7F8u);  // 00604438 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 0060443E push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0060443F movss [esp], xmm0
    Push(c, c.eax);  // 00604444 push eax
    CallAt(c, R32(0x922558u), 0x0060444B);  // 00604445 call [0x00922558]
    c.ecx = R32(c.esp + 0x1Cu);  // 0060444B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0060444F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00604456 add esp, 0x28
    return Ret(c);  // 00604459 ret
}

// BroLvl_piano_lupo_ChairAttachDetach_WaitNotify_605C20 (00605C20): the texts the_chair, attach, tag_weapon_right, detach; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x9221C4, 0x9224F8, 0x92250C; an SEH frame
void BroLvl_piano_lupo_ChairAttachDetach_WaitNotify_605C20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00605C20 push 0xFFFFFFFF
    Push(c, 0x353308u);  // 00605C22 push 0x353308
    c.eax = R32(c.fs_base);  // 00605C27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00605C2D push eax
    W32(c.fs_base, c.esp);  // 00605C2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00605C35 sub esp, 0x08
    Push(c, c.esi);  // 00605C38 push esi
    Push(c, 0x80E0E0u);  // 00605C39 push 0x80E0E0
    c.ecx = c.esp + 0x8u;  // 00605C3E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00605C47);  // 00605C42 call 0x0011EB50
    Push(c, 0x0u);  // 00605C47 push 0x00
    Push(c, 0x0u);  // 00605C49 push 0x00
    Push(c, 0x0u);  // 00605C4B push 0x00
    c.eax = c.esp + 0x10u;  // 00605C4D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00605C51 push 0xD786B4C
    Push(c, c.eax);  // 00605C56 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00605C57 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00605C65);  // 00605C5F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00605C65 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00605C68 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00605C6C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00605C6E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00605C7B);  // 00605C76 call 0x0011D640
    Push(c, 0x800B14u);  // 00605C7B push 0x800B14
    Push(c, c.ecx);  // 00605C80 push ecx
    c.ecx = R32(0x921F04u);  // 00605C81 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x8B8u);  // 00605C87 mov edx, [ecx+0x8B8]
    c.eax = c.esp;  // 00605C8D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00605C8F mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00605C93 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00605C9A);  // 00605C95 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00605C9A add esp, 0x08
    Push(c, 0x831E14u);  // 00605C9D push 0x831E14
    c.ecx = c.esp + 0xCu;  // 00605CA2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00605CAB);  // 00605CA6 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00605CAB mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 00605CB0 mov eax, [eax+0x8B8]
    c.ecx = c.esp + 0x8u;  // 00605CB6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00605CBA push ecx
    Push(c, c.eax);  // 00605CBB push eax
    Push(c, c.esi);  // 00605CBC push esi
    W32(c.esp + 0x20u, 0x1u);  // 00605CBD mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9224F8u), 0x00605CCB);  // 00605CC5 call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 00605CCB add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00605CCE lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00605CD2 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00605CDF);  // 00605CDA call 0x0011D640
    c.edx = R32(0x921F04u);  // 00605CDF mov edx, [0x00921F04]
    Push(c, 0x800B1Cu);  // 00605CE5 push 0x800B1C
    Push(c, c.ecx);  // 00605CEA push ecx
    c.ecx = R32(c.edx + 0x8B8u);  // 00605CEB mov ecx, [edx+0x8B8]
    c.eax = c.esp;  // 00605CF1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00605CF3 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00605CF7 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00605CFE);  // 00605CF9 call 0x0011E750
    Push(c, c.esi);  // 00605CFE push esi
    CallAt(c, R32(0x92250Cu), 0x00605D05);  // 00605CFF call [0x0092250C]
    c.ecx = R32(c.esp + 0x18u);  // 00605D05 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 00605D09 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 00605D0C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00605D13 pop esi
    c.esp = c.esp + 0x14u;  // 00605D14 add esp, 0x14
    return Ret(c);  // 00605D17 ret
}

// BroLvl_piano_lupo_WaitFrames_607540 (00607540): calls ScriptString_FromRep, Scr_WaitFrames, ScriptString_Release; the script interface's 0x9227C4, 0x9227E0, 0x9221A4; an SEH frame
void BroLvl_piano_lupo_WaitFrames_607540(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00607540 push 0xFFFFFFFF
    Push(c, 0x35353Cu);  // 00607542 push 0x35353C
    c.eax = R32(c.fs_base);  // 00607547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060754D push eax
    W32(c.fs_base, c.esp);  // 0060754E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00607555 push ecx
    Push(c, 0x0u);  // 00607556 push 0x00
    c.ecx = c.esp + 0x4u;  // 00607558 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0x1u);  // 0060755C mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D5D0, 0x00607569);  // 00607564 call 0x0011D5D0
    c.ecx = R32(0x921F18u);  // 00607569 mov ecx, [0x00921F18]
    c.eax = c.esp + 0x18u;  // 0060756F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00607573 push eax
    Push(c, c.ecx);  // 00607574 push ecx
    W8(c.esp + 0x14u, uint8_t(0x2u));  // 00607575 mov byte ptr [esp+0x14], 0x02
    CallAt(c, R32(0x9227C4u), 0x00607580);  // 0060757A call [0x009227C4]
    Push(c, 0x0u);  // 00607580 push 0x00
    CallAt(c, 0x0011E540, 0x00607587);  // 00607582 call 0x0011E540
    c.eax = R32(0x921F18u);  // 00607587 mov eax, [0x00921F18]
    c.edx = c.esp + 0x24u;  // 0060758C lea edx, [esp+0x24]
    Push(c, c.edx);  // 00607590 push edx
    Push(c, c.eax);  // 00607591 push eax
    CallAt(c, R32(0x9227E0u), 0x00607598);  // 00607592 call [0x009227E0]
    c.eax = R32(0x921F04u);  // 00607598 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 0060759D add esp, 0x14
    if (c.eax != 0) {  // 006075A2 jz 0x006075A9
        c.eax = c.eax + 0x4u;  // 006075A4 add eax, 0x04
        goto loc_006075AB;  // 006075A7 jmp 0x006075AB
    }
    c.eax = 0u;  // 006075A9 xor eax, eax
loc_006075AB:
    c.eax = R32(c.eax);  // 006075AB mov eax, [eax]
    Push(c, 0x286DC139u);  // 006075AD push 0x286DC139
    Push(c, c.eax);  // 006075B2 push eax
    CallAt(c, R32(0x9221A4u), 0x006075B9);  // 006075B3 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006075B9 add esp, 0x08
    c.ecx = c.esp;  // 006075BC lea ecx, [esp]
    W8(c.esp + 0xCu, uint8_t(0x1u));  // 006075BF mov byte ptr [esp+0x0C], 0x01
    CallAt(c, 0x0011D640, 0x006075C9);  // 006075C4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006075C9 lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 006075CD mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x006075D7);  // 006075D2 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006075D7 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006075DB mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006075E8);  // 006075E3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006075E8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006075EC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006075F3 add esp, 0x10
    return Ret(c);  // 006075F6 ret
}

// BroLvl_piano_lupo_WaitTillLoop_6079C0 (006079C0): the texts howitzer_fire; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x9228D4, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_6079C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006079C0 push 0xFFFFFFFF
    Push(c, 0x35359Au);  // 006079C2 push 0x35359A
    c.eax = R32(c.fs_base);  // 006079C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006079CD push eax
    W32(c.fs_base, c.esp);  // 006079CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006079D5 push ecx
    c.eax = R32(0x921F04u);  // 006079D6 mov eax, [0x00921F04]
    ua = c.eax;
    Push(c, c.esi);  // 006079DD push esi
    Push(c, c.edi);  // 006079DE push edi
    if (ua != 0) {  // 006079DF jz 0x006079E6
        c.eax = c.eax + 0x4u;  // 006079E1 add eax, 0x04
        goto loc_006079E8;  // 006079E4 jmp 0x006079E8
    }
    c.eax = 0u;  // 006079E6 xor eax, eax
loc_006079E8:
    c.eax = R32(c.eax);  // 006079E8 mov eax, [eax]
    Push(c, 0xB2C71186u);  // 006079EA push 0xB2C71186
    Push(c, c.eax);  // 006079EF push eax
    CallAt(c, R32(0x922188u), 0x006079F6);  // 006079F0 call [0x00922188]
    c.esi = R32(c.esp + 0x24u);  // 006079F6 mov esi, [esp+0x24]
    Push(c, 0xB660FB48u);  // 006079FA push 0xB660FB48
    Push(c, c.esi);  // 006079FF push esi
    CallAt(c, R32(0x922188u), 0x00607A06);  // 00607A00 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 00607A06 add esp, 0x10
    c.edi = 0x32AA25u;  // 00607A09 mov edi, 0x32AA25
    c.edi = c.edi;  // 00607A0E mov edi, edi
loc_00607A10:
    Push(c, c.edi);  // 00607A10 push edi
    Push(c, c.ecx);  // 00607A11 push ecx
    c.eax = c.esp;  // 00607A12 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00607A14 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00607A18 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00607A1F);  // 00607A1A call 0x0011E570
    Push(c, c.esi);  // 00607A1F push esi
    CallAt(c, R32(0x9228D4u), 0x00607A26);  // 00607A20 call [0x009228D4]
    c.esp = c.esp + 0xCu;  // 00607A26 add esp, 0x0C
    Push(c, 0x7FF7D8u);  // 00607A29 push 0x7FF7D8
    c.ecx = c.esp + 0x20u;  // 00607A2E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00607A37);  // 00607A32 call 0x0011EB50
    Push(c, 0x0u);  // 00607A37 push 0x00
    Push(c, 0x0u);  // 00607A39 push 0x00
    Push(c, 0x0u);  // 00607A3B push 0x00
    c.eax = c.esp + 0x28u;  // 00607A3D lea eax, [esp+0x28]
    Push(c, c.eax);  // 00607A41 push eax
    Push(c, c.esi);  // 00607A42 push esi
    W32(c.esp + 0x28u, 0x0u);  // 00607A43 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x00607A51);  // 00607A4B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00607A51 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00607A54 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00607A58 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00607A65);  // 00607A60 call 0x0011D640
    goto loc_00607A10;  // 00607A65 jmp 0x00607A10
}

// BroLvl_piano_lupo_WaitNotify_607A70 (00607A70): a piece of FUN_006079c0 (+0xB0); the texts binoc_artillery_done; calls ScrWait_NotifyName; the script interface's 0x9222C4
void BroLvl_piano_lupo_WaitNotify_607A70(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00607A70 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00607A77 jz 0x00607A7E
        c.ecx = c.eax + 0x4u;  // 00607A79 lea ecx, [eax+0x04]
        goto loc_00607A80;  // 00607A7C jmp 0x00607A80
    }
    c.ecx = 0u;  // 00607A7E xor ecx, ecx
loc_00607A80:
    Push(c, 0x80E378u);  // 00607A80 push 0x80E378
    Push(c, c.ecx);  // 00607A85 push ecx
    c.ecx = R32(c.ecx);  // 00607A86 mov ecx, [ecx]
    c.eax = c.esp;  // 00607A88 mov eax, esp
    W32(c.eax, c.ecx);  // 00607A8A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00607A91);  // 00607A8C call 0x0011E750
    Push(c, 0x0u);  // 00607A91 push 0x00
    Push(c, 0xAE32C20Du);  // 00607A93 push 0xAE32C20D
    Push(c, 0x2u);  // 00607A98 push 0x02
    CallAt(c, R32(0x9222C4u), 0x00607AA0);  // 00607A9A call [0x009222C4]
    c.eax = R32(0x921F04u);  // 00607AA0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00607AA5 add esp, 0x14
    if (c.eax != 0) {  // 00607AAA jz 0x00607AB1
        c.ecx = c.eax + 0x4u;  // 00607AAC lea ecx, [eax+0x04]
        goto loc_00607AB3;  // 00607AAF jmp 0x00607AB3
    }
    c.ecx = 0u;  // 00607AB1 xor ecx, ecx
loc_00607AB3:
    c.edx = R32(c.ecx);  // 00607AB3 mov edx, [ecx]
    Push(c, 0x80E378u);  // 00607AB5 push 0x80E378
    Push(c, c.ecx);  // 00607ABA push ecx
    c.eax = c.esp;  // 00607ABB mov eax, esp
    W32(c.eax, c.edx);  // 00607ABD mov [eax], edx
    CallAt(c, 0x0011E750, 0x00607AC4);  // 00607ABF call 0x0011E750
    Push(c, 0x0u);  // 00607AC4 push 0x00
    Push(c, 0xAE32C20Cu);  // 00607AC6 push 0xAE32C20C
    Push(c, 0x2u);  // 00607ACB push 0x02
    CallAt(c, R32(0x9222C4u), 0x00607AD3);  // 00607ACD call [0x009222C4]
    c.eax = R32(0x921F04u);  // 00607AD3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00607AD8 add esp, 0x14
    if (c.eax != 0) {  // 00607ADD jz 0x00607AE4
        c.ecx = c.eax + 0x4u;  // 00607ADF lea ecx, [eax+0x04]
        goto loc_00607AE6;  // 00607AE2 jmp 0x00607AE6
    }
    c.ecx = 0u;  // 00607AE4 xor ecx, ecx
loc_00607AE6:
    Push(c, 0x80E378u);  // 00607AE6 push 0x80E378
    Push(c, c.ecx);  // 00607AEB push ecx
    c.ecx = R32(c.ecx);  // 00607AEC mov ecx, [ecx]
    c.eax = c.esp;  // 00607AEE mov eax, esp
    W32(c.eax, c.ecx);  // 00607AF0 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00607AF7);  // 00607AF2 call 0x0011E750
    Push(c, 0x0u);  // 00607AF7 push 0x00
    Push(c, 0xAE32C20Bu);  // 00607AF9 push 0xAE32C20B
    Push(c, 0x2u);  // 00607AFE push 0x02
    CallAt(c, R32(0x9222C4u), 0x00607B06);  // 00607B00 call [0x009222C4]
    c.esp = c.esp + 0x14u;  // 00607B06 add esp, 0x14
    return Ret(c);  // 00607B09 ret
}

// BroLvl_piano_lupo_WaitTillLoop_6085D0 (006085D0): a piece of FUN_00608570 (+0x60); the texts artillery event over; calls Scr_EndOnString, Scr_WaitTill; the script interface's 0x922B20, 0x922238, 0x922444; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_6085D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F04u);  // 006085D0 mov eax, [0x00921F04]
    c.esp = c.esp - 0x20u;  // 006085D5 sub esp, 0x20
    ua = c.eax;
    Push(c, c.esi);  // 006085DA push esi
    if (ua != 0) {  // 006085DB jz 0x006085E2
        c.eax = c.eax + 0x4u;  // 006085DD add eax, 0x04
        goto loc_006085E4;  // 006085E0 jmp 0x006085E4
    }
    c.eax = 0u;  // 006085E2 xor eax, eax
loc_006085E4:
    c.eax = R32(c.eax);  // 006085E4 mov eax, [eax]
    Push(c, 0x80E3B4u);  // 006085E6 push 0x80E3B4
    Push(c, c.ecx);  // 006085EB push ecx
    c.ecx = c.esp;  // 006085EC mov ecx, esp
    W32(c.ecx, c.eax);  // 006085EE mov [ecx], eax
    CallAt(c, 0x0011D930, 0x006085F5);  // 006085F0 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006085F5 add esp, 0x08
    c.esi = 0x7652BC7Cu;  // 006085F8 mov esi, 0x7652BC7C
    c.ecx = c.ecx;  // 006085FD lea ecx, [ecx]
loc_00608600:
    c.eax = R32(0x921F04u);  // 00608600 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00608607 jz 0x0060860E
        c.ecx = c.eax + 0x4u;  // 00608609 lea ecx, [eax+0x04]
        goto loc_00608610;  // 0060860C jmp 0x00608610
    }
    c.ecx = 0u;  // 0060860E xor ecx, ecx
loc_00608610:
    Push(c, c.esi);  // 00608610 push esi
    Push(c, c.ecx);  // 00608611 push ecx
    c.ecx = R32(c.ecx);  // 00608612 mov ecx, [ecx]
    c.eax = c.esp;  // 00608614 mov eax, esp
    W32(c.eax, c.ecx);  // 00608616 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060861D);  // 00608618 call 0x0011E570
    c.edx = R32(0x921F04u);  // 0060861D mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 00608623 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00608629 push eax
    c.ecx = c.esp + 0x24u;  // 0060862A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0060862E push ecx
    CallAt(c, R32(0x922B20u), 0x00608635);  // 0060862F call [0x00922B20]
    c.edx = R32(c.eax);  // 00608635 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 00608637 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060863B mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0060863E mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 00608642 mov edx, [eax+0x08]
    Push(c, 0x3EB33333u);  // 00608645 push 0x3EB33333
    Push(c, 0x3E800000u);  // 0060864A push 0x3E800000
    W32(c.esp + 0x2Cu, c.edx);  // 0060864F mov [esp+0x2C], edx
    CallAt(c, R32(0x922238u), 0x00608659);  // 00608653 call [0x00922238]
    Push(c, 0x3FA66666u);  // 00608659 push 0x3FA66666
    FstpF(c, c.esp + 0x24u);  // 0060865E fstp [esp+0x24]
    Push(c, 0x3F333333u);  // 00608662 push 0x3F333333
    CallAt(c, R32(0x922238u), 0x0060866D);  // 00608667 call [0x00922238]
    c.edx = R32(c.esp + 0x28u);  // 0060866D mov edx, [esp+0x28]
    Push(c, 0x447A0000u);  // 00608671 push 0x447A0000
    FstpF(c, c.esp + 0x28u);  // 00608676 fstp [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0060867A mov ecx, [esp+0x28]
    c.eax = c.esp + 0x30u;  // 0060867E lea eax, [esp+0x30]
    Push(c, c.eax);  // 00608682 push eax
    Push(c, c.ecx);  // 00608683 push ecx
    Push(c, c.edx);  // 00608684 push edx
    CallAt(c, R32(0x922444u), 0x0060868B);  // 00608685 call [0x00922444]
    c.esp = c.esp + 0x30u;  // 0060868B add esp, 0x30
    goto loc_00608600;  // 0060868E jmp 0x00608600
}

// BroLvl_piano_lupo_WaitNotify_60BB20 (0060BB20): a piece of FUN_0060bae0 (+0x40); the texts gate kick done, event3_wave2 end; calls ScrWait_NotifyName, ScriptString_FromText, BroScr_GetFriendlyChainNode; the script interface's 0x922618
void BroLvl_piano_lupo_WaitNotify_60BB20(X86Context& c) {
    Push(c, c.ecx);  // 0060BB20 push ecx
    c.eax = R32(0x921F04u);  // 0060BB21 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0060BB28 jz 0x0060BB2F
        c.ecx = c.eax + 0x4u;  // 0060BB2A lea ecx, [eax+0x04]
        goto loc_0060BB31;  // 0060BB2D jmp 0x0060BB31
    }
    c.ecx = 0u;  // 0060BB2F xor ecx, ecx
loc_0060BB31:
    Push(c, 0x80E728u);  // 0060BB31 push 0x80E728
    Push(c, c.ecx);  // 0060BB36 push ecx
    c.ecx = R32(c.ecx);  // 0060BB37 mov ecx, [ecx]
    c.eax = c.esp;  // 0060BB39 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0060BB3B mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0060BB3F mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0060BB46);  // 0060BB41 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 0060BB46 add esp, 0x04
    c.ecx = c.esp;  // 0060BB49 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0060BB4B mov [esp+0x04], esp
    Push(c, 0x80E724u);  // 0060BB4F push 0x80E724
    CallAt(c, 0x0011EB50, 0x0060BB59);  // 0060BB54 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0060BB59 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0060BB5D push edx
    CallAt(c, 0x001AA3B0, 0x0060BB63);  // 0060BB5E call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0060BB63 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0060BB69 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 0060BB6F push eax
    Push(c, c.ecx);  // 0060BB70 push ecx
    CallAt(c, R32(0x922618u), 0x0060BB77);  // 0060BB71 call [0x00922618]
    c.eax = R32(0x921F04u);  // 0060BB77 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0060BB7C add esp, 0x10
    if (c.eax != 0) {  // 0060BB81 jz 0x0060BB88
        c.eax = c.eax + 0x4u;  // 0060BB83 add eax, 0x04
        goto loc_0060BB8A;  // 0060BB86 jmp 0x0060BB8A
    }
    c.eax = 0u;  // 0060BB88 xor eax, eax
loc_0060BB8A:
    c.edx = R32(c.eax);  // 0060BB8A mov edx, [eax]
    Push(c, 0x80E710u);  // 0060BB8C push 0x80E710
    Push(c, c.ecx);  // 0060BB91 push ecx
    c.ecx = c.esp;  // 0060BB92 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0060BB94 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 0060BB98 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x0060BB9F);  // 0060BB9A call 0x0011E750
    c.esp = c.esp + 0x4u;  // 0060BB9F add esp, 0x04
    c.ecx = c.esp;  // 0060BBA2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0060BBA4 mov [esp+0x04], esp
    Push(c, 0x80E70Cu);  // 0060BBA8 push 0x80E70C
    CallAt(c, 0x0011EB50, 0x0060BBB2);  // 0060BBAD call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0060BBB2 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0060BBB6 push eax
    CallAt(c, 0x001AA3B0, 0x0060BBBC);  // 0060BBB7 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0060BBBC mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0060BBC2 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 0060BBC8 push eax
    Push(c, c.edx);  // 0060BBC9 push edx
    CallAt(c, R32(0x922618u), 0x0060BBD0);  // 0060BBCA call [0x00922618]
    c.esp = c.esp + 0x14u;  // 0060BBD0 add esp, 0x14
    return Ret(c);  // 0060BBD3 ret
}

// BroLvl_piano_lupo_DeleteOnTrigger_WaitNotify_611E40 (00611E40): the texts trigger, delete; calls ScrWait_NotifyName, ScrHandle_GetString2C28, ScriptString_Release, Scr_HashScriptString, Scr_HashName, Scr_Wait; the script interface's 0x922540; an SEH frame
void BroLvl_piano_lupo_DeleteOnTrigger_WaitNotify_611E40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00611E40 push 0xFFFFFFFF
    Push(c, 0x353FB6u);  // 00611E42 push 0x353FB6
    c.eax = R32(c.fs_base);  // 00611E47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00611E4D push eax
    W32(c.fs_base, c.esp);  // 00611E4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00611E55 sub esp, 0x08
    Push(c, c.ebx);  // 00611E58 push ebx
    Push(c, c.esi);  // 00611E59 push esi
    Push(c, c.edi);  // 00611E5A push edi
    c.edi = R32(c.esp + 0x24u);  // 00611E5B mov edi, [esp+0x24]
    Push(c, 0x83AA58u);  // 00611E5F push 0x83AA58
    Push(c, c.ecx);  // 00611E64 push ecx
    c.eax = c.esp;  // 00611E65 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00611E67 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 00611E6B mov [eax], edi
    CallAt(c, 0x0011E750, 0x00611E72);  // 00611E6D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00611E72 add esp, 0x08
    c.eax = c.esp + 0xCu;  // 00611E75 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00611E79 push eax
    c.ecx = c.esp + 0x28u;  // 00611E7A lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x00611E83);  // 00611E7E call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 00611E86 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00611E8A setnz bl
    CallAt(c, 0x0011D640, 0x00611E92);  // 00611E8D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00611EF9;  // 00611E94 jz 0x00611EF9
    c.ecx = c.esp + 0xCu;  // 00611E96 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00611E9A push ecx
    c.ecx = c.esp + 0x28u;  // 00611E9B lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x00611EA4);  // 00611E9F call 0x0011A0D0
    Push(c, c.eax);  // 00611EA4 push eax
    c.edx = c.esp + 0x14u;  // 00611EA5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00611EA9 push edx
    W32(c.esp + 0x24u, 0x0u);  // 00611EAA mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D8B0, 0x00611EB7);  // 00611EB2 call 0x0011D8B0
    c.esi = R32(c.eax);  // 00611EB7 mov esi, [eax]
    c.esp = c.esp + 0x8u;  // 00611EB9 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00611EBC lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00611EC0 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00611ECD);  // 00611EC8 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 00611ECD lea eax, [esp+0x24]
    Push(c, 0x7F513Cu);  // 00611ED1 push 0x7F513C
    Push(c, c.eax);  // 00611ED6 push eax
    CallAt(c, 0x0011D890, 0x00611EDC);  // 00611ED7 call 0x0011D890
    c.ecx = R32(c.eax);  // 00611EDC mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 00611EDE add esp, 0x08
    if (c.esi != c.ecx) goto loc_00611EF9;  // 00611EE3 jnz 0x00611EF9
    Push(c, 0x3F800000u);  // 00611EE5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00611EEF);  // 00611EEA call 0x0011E4F0
    Push(c, c.edi);  // 00611EEF push edi
    CallAt(c, R32(0x922540u), 0x00611EF6);  // 00611EF0 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00611EF6 add esp, 0x08
loc_00611EF9:
    c.ecx = R32(c.esp + 0x14u);  // 00611EF9 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00611EFD pop edi
    c.esi = Pop(c);  // 00611EFE pop esi
    W32(c.fs_base, c.ecx);  // 00611EFF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00611F06 pop ebx
    c.esp = c.esp + 0x14u;  // 00611F07 add esp, 0x14
    return Ret(c);  // 00611F0A ret
}

// BroLvl_piano_lupo_WaitLoop_621860 (00621860): the texts axis; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_Free; the script interface's 0x9223D0; a loop; an SEH frame
void BroLvl_piano_lupo_WaitLoop_621860(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00621860 push 0xFFFFFFFF
    Push(c, 0x354ED8u);  // 00621862 push 0x354ED8
    c.eax = R32(c.fs_base);  // 00621867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062186D push eax
    W32(c.fs_base, c.esp);  // 0062186E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00621875 sub esp, 0x0C
    Push(c, c.ebp);  // 00621878 push ebp
    c.ebp = 0u;  // 00621879 xor ebp, ebp
    Push(c, c.esi);  // 0062187B push esi
    Push(c, c.edi);  // 0062187C push edi
    W32(c.esp + 0xCu, c.ebp);  // 0062187D mov [esp+0x0C], ebp
    W32(c.esp + 0x10u, c.ebp);  // 00621881 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 00621885 mov [esp+0x14], ebp
    c.edi = R32(c.esp + 0x2Cu);  // 00621889 mov edi, [esp+0x2C]
    c.esi = R32(c.esp + 0x28u);  // 0062188D mov esi, [esp+0x28]
    W32(c.esp + 0x20u, c.ebp);  // 00621891 mov [esp+0x20], ebp
    goto loc_006218A0;  // 00621895 jmp 0x006218A0
loc_006218A0:
    Push(c, 0x83208Cu);  // 006218A0 push 0x83208C
    c.ecx = c.esp + 0x2Cu;  // 006218A5 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x006218AE);  // 006218A9 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 006218AE lea eax, [esp+0x28]
    Push(c, c.eax);  // 006218B2 push eax
    c.ecx = c.esp + 0x10u;  // 006218B3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006218B7 push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006218B8 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9223D0u), 0x006218C3);  // 006218BD call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006218C3 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 006218C6 lea ecx, [esp+0x28]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 006218CA mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x006218D4);  // 006218CF call 0x0011D640
    if (int32_t(R32(c.esp + 0x14u)) > int32_t(c.esi)) {  // 006218D8 jle 0x006218EE
        Push(c, c.ecx);  // 006218DA push ecx
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 006218DB cvtsi2ss xmm0, edi
        W32(c.esp, c.xmm[0].u[0]);  // 006218DF movss [esp], xmm0
        CallAt(c, 0x0011E4F0, 0x006218E9);  // 006218E4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006218E9 add esp, 0x04
        goto loc_006218A0;  // 006218EC jmp 0x006218A0
    }
    c.eax = R32(c.esp + 0xCu);  // 006218EE mov eax, [esp+0x0C]
    c.edi = Pop(c);  // 006218F2 pop edi
    c.esi = Pop(c);  // 006218F3 pop esi
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006218F6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    c.ebp = Pop(c);  // 006218FE pop ebp
    if (ua != ub) {  // 006218FF jz 0x0062190A
        Push(c, c.eax);  // 00621901 push eax
        CallAt(c, 0x002F5E10, 0x00621907);  // 00621902 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00621907 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 0062190A mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0062190E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00621915 add esp, 0x18
    return Ret(c);  // 00621918 ret
}

// BroLvl_piano_lupo_WaitFramesLoop_623A60 (00623A60): the texts ev8_kill_straglers; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTillOutputEnt_ORAN, Scr_WaitFrames; the script interface's 0x9221C4, 0x922B90, 0x922558; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitFramesLoop_623A60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00623A60 push 0xFFFFFFFF
    Push(c, 0x3550ECu);  // 00623A62 push 0x3550EC
    c.eax = R32(c.fs_base);  // 00623A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00623A6D push eax
    W32(c.fs_base, c.esp);  // 00623A6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00623A75 sub esp, 0x14
    Push(c, c.ebx);  // 00623A78 push ebx
    Push(c, c.esi);  // 00623A79 push esi
    Push(c, c.edi);  // 00623A7A push edi
    Push(c, 0x81076Cu);  // 00623A7B push 0x81076C
    c.ecx = c.esp + 0x10u;  // 00623A80 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00623A89);  // 00623A84 call 0x0011EB50
    Push(c, 0x0u);  // 00623A89 push 0x00
    Push(c, 0x0u);  // 00623A8B push 0x00
    Push(c, 0x0u);  // 00623A8D push 0x00
    c.eax = c.esp + 0x18u;  // 00623A8F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00623A93 push 0xD786B4C
    Push(c, c.eax);  // 00623A98 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 00623A99 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00623AA7);  // 00623AA1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00623AA7 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00623AAA lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00623AAE mov edi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00623AB0 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00623ABD);  // 00623AB8 call 0x0011D640
    W32(c.esp + 0xCu, 0x0u);  // 00623ABD mov dword ptr [esp+0x0C], 0x00
    c.ebx = 0xE2A210CFu;  // 00623AC5 mov ebx, 0xE2A210CF
    c.ebx = c.ebx;  // 00623ACA lea ebx, [ebx]
loc_00623AD0:
    c.ecx = c.esp + 0xCu;  // 00623AD0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00623AD4 push ecx
    Push(c, c.ebx);  // 00623AD5 push ebx
    Push(c, c.ecx);  // 00623AD6 push ecx
    c.eax = c.esp;  // 00623AD7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00623AD9 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00623ADD mov [eax], edi
    CallAt(c, 0x004B1590, 0x00623AE4);  // 00623ADF call 0x004B1590
    c.xmm[0] = X86Xmm{};  // 00623AE4 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x18u);  // 00623AE7 mov esi, [esp+0x18]
    Push(c, c.esi);  // 00623AEB push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00623AEC movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00623AF2 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00623AF8 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922B90u), 0x00623B04);  // 00623AFE call [0x00922B90]
    c.esp = c.esp + 0x10u;  // 00623B04 add esp, 0x10
    c.edx = c.esp + 0x14u;  // 00623B07 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00623B0B push edx
    c.eax = c.eax + 0x64u;  // 00623B0C add eax, 0x64
    Push(c, c.ecx);  // 00623B0F push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00623B10 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00623B14 movss [esp], xmm0
    Push(c, c.esi);  // 00623B19 push esi
    CallAt(c, R32(0x922558u), 0x00623B20);  // 00623B1A call [0x00922558]
    Push(c, 0x0u);  // 00623B20 push 0x00
    CallAt(c, 0x0011E540, 0x00623B27);  // 00623B22 call 0x0011E540
    c.esp = c.esp + 0x10u;  // 00623B27 add esp, 0x10
    goto loc_00623AD0;  // 00623B2A jmp 0x00623AD0
}

// BroLvl_piano_lupo_StukaBreakApart_WaitTill_624D10 (00624D10): a piece of BroLvl_piano_lupo_StukaBreakApart (+0xB70); calls Scr_WaitTill, Scr_AddThreadImport
void BroLvl_piano_lupo_StukaBreakApart_WaitTill_624D10(X86Context& c) {
    c.eax = R32(0x921F04u);  // 00624D10 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00624D17 jz 0x00624D1E
        c.ecx = c.eax + 0x4u;  // 00624D19 lea ecx, [eax+0x04]
        goto loc_00624D20;  // 00624D1C jmp 0x00624D20
    }
    c.ecx = 0u;  // 00624D1E xor ecx, ecx
loc_00624D20:
    c.eax = 0x1955BF52u;  // 00624D20 mov eax, 0x1955BF52
    Push(c, c.eax);  // 00624D25 push eax
    Push(c, c.ecx);  // 00624D26 push ecx
    c.ecx = R32(c.ecx);  // 00624D27 mov ecx, [ecx]
    c.eax = c.esp;  // 00624D29 mov eax, esp
    W32(c.eax, c.ecx);  // 00624D2B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00624D32);  // 00624D2D call 0x0011E570
    c.eax = R32(0x921F04u);  // 00624D32 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00624D37 add esp, 0x08
    if (c.eax != 0) {  // 00624D3C jz 0x00624D43
        c.ecx = c.eax + 0x4u;  // 00624D3E lea ecx, [eax+0x04]
        goto loc_00624D45;  // 00624D41 jmp 0x00624D45
    }
    c.ecx = 0u;  // 00624D43 xor ecx, ecx
loc_00624D45:
    c.edx = R32(c.ecx);  // 00624D45 mov edx, [ecx]
    Push(c, c.ecx);  // 00624D47 push ecx
    c.eax = c.esp;  // 00624D48 mov eax, esp
    Push(c, 0x606E10u);  // 00624D4A push 0x606E10
    Push(c, 0x0u);  // 00624D4F push 0x00
    Push(c, 0x0u);  // 00624D51 push 0x00
    Push(c, 0x0u);  // 00624D53 push 0x00
    Push(c, 0x0u);  // 00624D55 push 0x00
    W32(c.eax, c.edx);  // 00624D57 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00624D5E);  // 00624D59 call 0x0011A910
    c.eax = R32(0x921F04u);  // 00624D5E mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00624D63 add esp, 0x18
    if (c.eax != 0) {  // 00624D68 jz 0x00624D6F
        c.eax = c.eax + 0x4u;  // 00624D6A add eax, 0x04
        goto loc_00624D71;  // 00624D6D jmp 0x00624D71
    }
    c.eax = 0u;  // 00624D6F xor eax, eax
loc_00624D71:
    c.eax = R32(c.eax);  // 00624D71 mov eax, [eax]
    Push(c, c.ecx);  // 00624D73 push ecx
    c.ecx = c.esp;  // 00624D74 mov ecx, esp
    Push(c, 0x617CE0u);  // 00624D76 push 0x617CE0
    Push(c, 0x0u);  // 00624D7B push 0x00
    Push(c, 0x0u);  // 00624D7D push 0x00
    Push(c, 0x0u);  // 00624D7F push 0x00
    Push(c, 0x0u);  // 00624D81 push 0x00
    W32(c.ecx, c.eax);  // 00624D83 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00624D8A);  // 00624D85 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00624D8A add esp, 0x18
    return Ret(c);  // 00624D8D ret
}

// BroLvl_piano_lupo_WaitLoop_625B58 (00625B58): a piece of FUN_00625ad0 (+0x88); the texts axis; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_Free; the script interface's 0x9223D0, 0x92220C; a loop
void BroLvl_piano_lupo_WaitLoop_625B58(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00625B58 lea esp, [esp]
loc_00625B60:
    Push(c, 0x83208Cu);  // 00625B60 push 0x83208C
    c.ecx = c.esp + 0xCu;  // 00625B65 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00625B6E);  // 00625B69 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00625B6E lea edx, [esp+0x08]
    Push(c, c.edx);  // 00625B72 push edx
    c.eax = c.esp + 0x10u;  // 00625B73 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00625B77 push eax
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 00625B78 mov byte ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9223D0u), 0x00625B83);  // 00625B7D call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00625B83 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00625B86 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00625B8A mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00625B93);  // 00625B8E call 0x0011D640
    if (int32_t(R32(c.esp + 0x14u)) > int32_t(c.esi)) {  // 00625B97 jle 0x00625BA8
        Push(c, 0x3F800000u);  // 00625B99 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x00625BA3);  // 00625B9E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00625BA3 add esp, 0x04
        goto loc_00625B60;  // 00625BA6 jmp 0x00625B60
    }
    c.ecx = R32(c.esp + 0x30u);  // 00625BA8 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00625BAC push ecx
    CallAt(c, 0x0011E4F0, 0x00625BB2);  // 00625BAD call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 00625BB2 mov eax, [esp+0x2C]
    Push(c, c.esi);  // 00625BB6 push esi
    Push(c, c.esi);  // 00625BB7 push esi
    c.edx = c.esp + 0x38u;  // 00625BB8 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00625BBC push edx
    Push(c, c.eax);  // 00625BBD push eax
    CallAt(c, R32(0x92220Cu), 0x00625BC4);  // 00625BBE call [0x0092220C]
    c.eax = R32(c.esp + 0x20u);  // 00625BC4 mov eax, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 00625BC8 add esp, 0x14
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00625BCD mov byte ptr [esp+0x20], 0x00
    if (ua != ub) {  // 00625BD2 jz 0x00625BDD
        Push(c, c.eax);  // 00625BD4 push eax
        CallAt(c, 0x002F5E10, 0x00625BDA);  // 00625BD5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00625BDA add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00625BDD lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00625BE1 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00625BEE);  // 00625BE9 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00625BEE mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 00625BF2 pop esi
    W32(c.fs_base, c.ecx);  // 00625BF3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00625BFA pop ebx
    c.esp = c.esp + 0x1Cu;  // 00625BFB add esp, 0x1C
    return Ret(c);  // 00625BFE ret
}

// BroLvl_piano_lupo_AaTruckStart_WaitTillLoop_642AE0 (00642AE0): a piece of BroLvl_piano_lupo_AaTruckStart (+0x400); the texts sound_done; calls ScrField_script_sound, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, ScriptString_Copy, Scr_HashName, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_AaTruckStart_WaitTillLoop_642AE0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00642AE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00642AE6 push 0xFFFFFFFF
    Push(c, 0x357225u);  // 00642AE8 push 0x357225
    Push(c, c.eax);  // 00642AED push eax
    W32(c.fs_base, c.esp);  // 00642AEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00642AF5 sub esp, 0x0C
    Push(c, c.ebx);  // 00642AF8 push ebx
    Push(c, c.esi);  // 00642AF9 push esi
    c.esi = R32(c.esp + 0x24u);  // 00642AFA mov esi, [esp+0x24]
    Push(c, c.edi);  // 00642AFE push edi
    c.ebx = 0x4DCDBD16u;  // 00642AFF mov ebx, 0x4DCDBD16
loc_00642B04:
    Push(c, c.ecx);  // 00642B04 push ecx
    c.eax = c.esp;  // 00642B05 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00642B07 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00642B0B mov [eax], esi
    CallAt(c, 0x00190700, 0x00642B12);  // 00642B0D call 0x00190700
    Push(c, c.eax);  // 00642B12 push eax
    c.eax = c.esp + 0x18u;  // 00642B13 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00642B17 push eax
    CallAt(c, 0x0011D8B0, 0x00642B1D);  // 00642B18 call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 00642B1D mov ecx, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00642B23 add esp, 0x0C
    Push(c, c.eax);  // 00642B26 push eax
    c.ecx = c.ecx + 0x8F4u;  // 00642B27 add ecx, 0x8F4
    CallAt(c, 0x00461120, 0x00642B32);  // 00642B2D call 0x00461120
    Push(c, c.eax);  // 00642B32 push eax
    c.ecx = c.esp + 0x2Cu;  // 00642B33 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D5E0, 0x00642B3C);  // 00642B37 call 0x0011D5E0
    c.edi = c.eax;  // 00642B3C mov edi, eax
    c.ecx = c.esp + 0x14u;  // 00642B3E lea ecx, [esp+0x14]
    Push(c, 0x808CC0u);  // 00642B42 push 0x808CC0
    Push(c, c.ecx);  // 00642B47 push ecx
    W32(c.esp + 0x28u, 0x0u);  // 00642B48 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D890, 0x00642B55);  // 00642B50 call 0x0011D890
    c.eax = R32(c.eax);  // 00642B55 mov eax, [eax]
    Push(c, 0x0u);  // 00642B57 push 0x00
    Push(c, 0x0u);  // 00642B59 push 0x00
    Push(c, c.eax);  // 00642B5B push eax
    Push(c, c.edi);  // 00642B5C push edi
    Push(c, c.esi);  // 00642B5D push esi
    CallAt(c, R32(0x9221DCu), 0x00642B64);  // 00642B5E call [0x009221DC]
    c.esp = c.esp + 0x1Cu;  // 00642B64 add esp, 0x1C
    c.ecx = c.esp + 0x28u;  // 00642B67 lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00642B6B mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00642B78);  // 00642B73 call 0x0011D640
    Push(c, c.ebx);  // 00642B78 push ebx
    Push(c, c.ecx);  // 00642B79 push ecx
    c.eax = c.esp;  // 00642B7A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00642B7C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00642B80 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00642B87);  // 00642B82 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00642B87 add esp, 0x08
    goto loc_00642B04;  // 00642B8A jmp 0x00642B04
}

// BroLvl_piano_lupo_RunOn_642E40 (00642E40): calls ScriptString_Copy, FUN_00642c70, ScriptString_Release; an SEH frame
void BroLvl_piano_lupo_RunOn_642E40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00642E40 push 0xFFFFFFFF
    Push(c, 0x35726Bu);  // 00642E42 push 0x35726B
    c.eax = R32(c.fs_base);  // 00642E47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00642E4D push eax
    W32(c.fs_base, c.esp);  // 00642E4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00642E55 sub esp, 0x18
    c.edx = R32(c.esp + 0x30u);  // 00642E58 mov edx, [esp+0x30]
    LoadSS(c, 0, R32(0x83EB24u));  // 00642E5C movss xmm0, dword ptr [0x0083EB24]
    LoadSS(c, 1, R32(0x83ECE8u));  // 00642E64 movss xmm1, dword ptr [0x0083ECE8]
    Push(c, c.edx);  // 00642E6C push edx
    c.esp = c.esp - 0x18u;  // 00642E6D sub esp, 0x18
    c.edx = c.esp;  // 00642E70 mov edx, esp
    c.eax = 0x3u;  // 00642E72 mov eax, 0x03
    W32(c.edx, c.eax);  // 00642E77 mov [edx], eax
    c.ecx = 0xDu;  // 00642E79 mov ecx, 0x0D
    W32(c.edx + 0x4u, c.ecx);  // 00642E7E mov [edx+0x04], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00642E81 movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 00642E87 mov eax, [esp+0x24]
    W32(c.edx + 0x8u, c.eax);  // 00642E8B mov [edx+0x08], eax
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00642E8E movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 00642E94 movss xmm1, dword ptr [0x0083EBF8]
    c.ecx = R32(c.esp + 0x28u);  // 00642E9C mov ecx, [esp+0x28]
    W32(c.edx + 0xCu, c.ecx);  // 00642EA0 mov [edx+0x0C], ecx
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 00642EA3 movss [esp+0x2C], xmm1
    c.eax = R32(c.esp + 0x2Cu);  // 00642EA9 mov eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00642EAD movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 00642EB3 mov ecx, [esp+0x30]
    W32(c.edx + 0x10u, c.eax);  // 00642EB7 mov [edx+0x10], eax
    Push(c, c.ecx);  // 00642EBA push ecx
    W32(c.edx + 0x14u, c.ecx);  // 00642EBB mov [edx+0x14], ecx
    c.edx = c.esp + 0x4Cu;  // 00642EBE lea edx, [esp+0x4C]
    c.ecx = c.esp;  // 00642EC2 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 00642EC4 mov [esp+0x50], esp
    Push(c, c.edx);  // 00642EC8 push edx
    W32(c.esp + 0x44u, 0x0u);  // 00642EC9 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D5E0, 0x00642ED6);  // 00642ED1 call 0x0011D5E0
    Push(c, c.ecx);  // 00642ED6 push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00642ED7 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 00642EDB mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00642EDD mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 00642EE1 mov [eax], ecx
    CallAt(c, 0x00642C70, 0x00642EE8);  // 00642EE3 call 0x00642C70
    c.esp = c.esp + 0x24u;  // 00642EE8 add esp, 0x24
    c.ecx = c.esp + 0x2Cu;  // 00642EEB lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00642EEF mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00642EFC);  // 00642EF7 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00642EFC mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 00642F00 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 00642F07 add esp, 0x24
    return Ret(c);  // 00642F0A ret
}

// BroLvl_piano_lupo_WaitNotify_60E4B0_PIANLUPO (0060E4B0): a piece of FUN_0060bae0 (+0x40); the texts gate kick done, event3_wave2 end; calls ScrWait_NotifyName, ScriptString_FromText, BroScr_GetFriendlyChainNode; the script interface's 0x922618 (the same code as BroLvl_piano_lupo_WaitNotify_60BB20, 0x0060BB20, of PIANLUPO)
void BroLvl_piano_lupo_WaitNotify_60E4B0_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 0060E4B0 push ecx
    c.eax = R32(0x921F04u);  // 0060E4B1 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0060E4B8 jz 0x0060E4BF
        c.ecx = c.eax + 0x4u;  // 0060E4BA lea ecx, [eax+0x04]
        goto loc_0060E4C1;  // 0060E4BD jmp 0x0060E4C1
    }
    c.ecx = 0u;  // 0060E4BF xor ecx, ecx
loc_0060E4C1:
    Push(c, 0x80EBB0u);  // 0060E4C1 push 0x80EBB0
    Push(c, c.ecx);  // 0060E4C6 push ecx
    c.ecx = R32(c.ecx);  // 0060E4C7 mov ecx, [ecx]
    c.eax = c.esp;  // 0060E4C9 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0060E4CB mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0060E4CF mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0060E4D6);  // 0060E4D1 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 0060E4D6 add esp, 0x04
    c.ecx = c.esp;  // 0060E4D9 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0060E4DB mov [esp+0x04], esp
    Push(c, 0x80EBACu);  // 0060E4DF push 0x80EBAC
    CallAt(c, 0x0011EB50, 0x0060E4E9);  // 0060E4E4 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0060E4E9 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0060E4ED push edx
    CallAt(c, 0x001AA3B0, 0x0060E4F3);  // 0060E4EE call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0060E4F3 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0060E4F9 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 0060E4FF push eax
    Push(c, c.ecx);  // 0060E500 push ecx
    CallAt(c, R32(0x922618u), 0x0060E507);  // 0060E501 call [0x00922618]
    c.eax = R32(0x921F04u);  // 0060E507 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0060E50C add esp, 0x10
    if (c.eax != 0) {  // 0060E511 jz 0x0060E518
        c.eax = c.eax + 0x4u;  // 0060E513 add eax, 0x04
        goto loc_0060E51A;  // 0060E516 jmp 0x0060E51A
    }
    c.eax = 0u;  // 0060E518 xor eax, eax
loc_0060E51A:
    c.edx = R32(c.eax);  // 0060E51A mov edx, [eax]
    Push(c, 0x80EB9Cu);  // 0060E51C push 0x80EB9C
    Push(c, c.ecx);  // 0060E521 push ecx
    c.ecx = c.esp;  // 0060E522 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0060E524 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 0060E528 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x0060E52F);  // 0060E52A call 0x0011E750
    c.esp = c.esp + 0x4u;  // 0060E52F add esp, 0x04
    c.ecx = c.esp;  // 0060E532 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0060E534 mov [esp+0x04], esp
    Push(c, 0x80EB98u);  // 0060E538 push 0x80EB98
    CallAt(c, 0x0011EB50, 0x0060E542);  // 0060E53D call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0060E542 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0060E546 push eax
    CallAt(c, 0x001AA3B0, 0x0060E54C);  // 0060E547 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0060E54C mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0060E552 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 0060E558 push eax
    Push(c, c.edx);  // 0060E559 push edx
    CallAt(c, R32(0x922618u), 0x0060E560);  // 0060E55A call [0x00922618]
    c.esp = c.esp + 0x14u;  // 0060E560 add esp, 0x14
    return Ret(c);  // 0060E563 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00604380) { decomp::BroLvl_piano_lupo_WaitTill_604380(ctx); }
DECOMP_FUNC(00605C20) { decomp::BroLvl_piano_lupo_ChairAttachDetach_WaitNotify_605C20(ctx); }
DECOMP_FUNC(00607540) { decomp::BroLvl_piano_lupo_WaitFrames_607540(ctx); }
DECOMP_FUNC(006079C0) { decomp::BroLvl_piano_lupo_WaitTillLoop_6079C0(ctx); }
DECOMP_FUNC(00607A70) { decomp::BroLvl_piano_lupo_WaitNotify_607A70(ctx); }
DECOMP_FUNC(006085D0) { decomp::BroLvl_piano_lupo_WaitTillLoop_6085D0(ctx); }
DECOMP_FUNC(0060BB20) { decomp::BroLvl_piano_lupo_WaitNotify_60BB20(ctx); }
DECOMP_FUNC(00611E40) { decomp::BroLvl_piano_lupo_DeleteOnTrigger_WaitNotify_611E40(ctx); }
DECOMP_FUNC(00621860) { decomp::BroLvl_piano_lupo_WaitLoop_621860(ctx); }
DECOMP_FUNC(00623A60) { decomp::BroLvl_piano_lupo_WaitFramesLoop_623A60(ctx); }
DECOMP_FUNC(00624D10) { decomp::BroLvl_piano_lupo_StukaBreakApart_WaitTill_624D10(ctx); }
DECOMP_FUNC(00625B58) { decomp::BroLvl_piano_lupo_WaitLoop_625B58(ctx); }
DECOMP_FUNC(00642AE0) { decomp::BroLvl_piano_lupo_AaTruckStart_WaitTillLoop_642AE0(ctx); }
DECOMP_FUNC(00642E40) { decomp::BroLvl_piano_lupo_RunOn_642E40(ctx); }
DECOMP_FUNC(0060E4B0) { decomp::BroLvl_piano_lupo_WaitNotify_60E4B0_PIANLUPO(ctx); }
