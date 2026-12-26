// script / TROINA mission section, agent 1 round 77: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_WaitNotify_6644D0 (006644D0): the texts script_origin, movedone; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x92250C, 0x922B20, 0x9222F0, 0x9224FC, 0x922794, 0x9221A4, 0x922540; an SEH frame
void BroLvl_troina_WaitNotify_6644D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006644D0 push 0xFFFFFFFF
    Push(c, 0x358CCAu);  // 006644D2 push 0x358CCA
    c.eax = R32(c.fs_base);  // 006644D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006644DD push eax
    W32(c.fs_base, c.esp);  // 006644DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006644E5 sub esp, 0x34
    c.eax = R32(0x921F60u);  // 006644E8 mov eax, [0x00921F60]
    Push(c, c.esi);  // 006644ED push esi
    Push(c, c.eax);  // 006644EE push eax
    CallAt(c, R32(0x92250Cu), 0x006644F5);  // 006644EF call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 006644F5 add esp, 0x04
    Push(c, 0x83AB88u);  // 006644F8 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 006644FD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00664506);  // 00664501 call 0x0011EB50
    c.ecx = R32(0x921F60u);  // 00664506 mov ecx, [0x00921F60]
    Push(c, c.ecx);  // 0066450C push ecx
    c.edx = c.esp + 0x24u;  // 0066450D lea edx, [esp+0x24]
    Push(c, c.edx);  // 00664511 push edx
    W32(c.esp + 0x48u, 0x0u);  // 00664512 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x00664520);  // 0066451A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00664520 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00664522 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 00664526 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00664529 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 0066452D mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00664530 push 0x00
    c.ecx = c.esp + 0x14u;  // 00664532 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00664536 push ecx
    c.edx = c.esp + 0x14u;  // 00664537 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0066453B push edx
    W32(c.esp + 0x24u, c.eax);  // 0066453C mov [esp+0x24], eax
    CallAt(c, R32(0x9222F0u), 0x00664546);  // 00664540 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00664546 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00664549 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0066454D mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0066454F mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066455C);  // 00664557 call 0x0011D640
    c.eax = R32(0x921F60u);  // 0066455C mov eax, [0x00921F60]
    Push(c, c.esi);  // 00664561 push esi
    Push(c, c.eax);  // 00664562 push eax
    CallAt(c, R32(0x9224FCu), 0x00664569);  // 00664563 call [0x009224FC]
    c.ecx = R32(0x921F60u);  // 00664569 mov ecx, [0x00921F60]
    Push(c, c.ecx);  // 0066456F push ecx
    c.edx = c.esp + 0x38u;  // 00664570 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00664574 push edx
    CallAt(c, R32(0x922B20u), 0x0066457B);  // 00664575 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0066457B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0066457D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00664580 mov eax, [eax+0x08]
    Push(c, 0x3E4CCCCDu);  // 00664583 push 0x3E4CCCCD
    Push(c, 0x3E19999Au);  // 00664588 push 0x3E19999A
    W32(c.esp + 0x20u, c.ecx);  // 0066458D mov [esp+0x20], ecx
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 00664591 movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB3Cu));  // 00664597 addss xmm2, [0x0083EB3C]
    Push(c, 0x3ECCCCCDu);  // 0066459F push 0x3ECCCCCD
    c.ecx = c.esp + 0x30u;  // 006645A4 lea ecx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.eax);  // 006645A8 mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 006645AC movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC84u));  // 006645B2 addss xmm0, [0x0083EC84]
    Push(c, c.ecx);  // 006645BA push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 006645BB mov [esp+0x2C], edx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 006645BF movss xmm1, dword ptr [esp+0x2C]
    Push(c, c.esi);  // 006645C5 push esi
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 006645C6 movss [esp+0x38], xmm2
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 006645CC movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006645D2 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922794u), 0x006645DE);  // 006645D8 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 006645DE add esp, 0x24
    Push(c, 0x83AC7Cu);  // 006645E1 push 0x83AC7C
    Push(c, c.ecx);  // 006645E6 push ecx
    c.eax = c.esp;  // 006645E7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006645E9 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006645ED mov [eax], esi
    CallAt(c, 0x0011E750, 0x006645F4);  // 006645EF call 0x0011E750
    c.eax = R32(0x921F4Cu);  // 006645F4 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006645F9 add esp, 0x08
    if (c.eax != 0) {  // 006645FE jz 0x00664605
        c.eax = c.eax + 0x4u;  // 00664600 add eax, 0x04
        goto loc_00664607;  // 00664603 jmp 0x00664607
    }
    c.eax = 0u;  // 00664605 xor eax, eax
loc_00664607:
    c.edx = R32(c.eax);  // 00664607 mov edx, [eax]
    Push(c, 0xAA564E06u);  // 00664609 push 0xAA564E06
    Push(c, c.edx);  // 0066460E push edx
    CallAt(c, R32(0x9221A4u), 0x00664615);  // 0066460F call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00664615 mov eax, [0x00921F4C]
    W32(c.eax + 0x8A8u, 0x1u);  // 0066461A mov dword ptr [eax+0x8A8], 0x01
    c.ecx = R32(0x921F60u);  // 00664624 mov ecx, [0x00921F60]
    Push(c, c.ecx);  // 0066462A push ecx
    CallAt(c, R32(0x92250Cu), 0x00664631);  // 0066462B call [0x0092250C]
    Push(c, c.esi);  // 00664631 push esi
    CallAt(c, R32(0x922540u), 0x00664638);  // 00664632 call [0x00922540]
    c.ecx = R32(c.esp + 0x48u);  // 00664638 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x10u;  // 0066463C add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0066463F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00664646 pop esi
    c.esp = c.esp + 0x40u;  // 00664647 add esp, 0x40
    return Ret(c);  // 0066464A ret
}

// BroLvl_troina_WaitTillLoop_664650 (00664650): calls Scr_WaitTill; the script interface's 0x922188, 0x9224C8, 0x922620, 0x92261C, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitTillLoop_664650(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00664650 push 0xFFFFFFFF
    Push(c, 0x358CDCu);  // 00664652 push 0x358CDC
    c.eax = R32(c.fs_base);  // 00664657 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066465D push eax
    W32(c.fs_base, c.esp);  // 0066465E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00664665 sub esp, 0x30
    Push(c, c.ebx);  // 00664668 push ebx
    Push(c, c.ebp);  // 00664669 push ebp
    Push(c, c.esi);  // 0066466A push esi
    Push(c, c.edi);  // 0066466B push edi
    c.esi = R32(c.esp + 0x54u);  // 0066466C mov esi, [esp+0x54]
    Push(c, 0x6730AE8u);  // 00664670 push 0x6730AE8
    Push(c, c.esi);  // 00664675 push esi
    W32(c.esp + 0x50u, 0x0u);  // 00664676 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x922188u), 0x00664684);  // 0066467E call [0x00922188]
    c.edi = R32(c.esp + 0x58u);  // 00664684 mov edi, [esp+0x58]
    Push(c, 0x6730AE8u);  // 00664688 push 0x6730AE8
    Push(c, c.edi);  // 0066468D push edi
    CallAt(c, R32(0x922188u), 0x00664694);  // 0066468E call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 00664694 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 00664699 add esp, 0x10
    if (c.eax != 0) {  // 0066469E jz 0x006646A5
        c.eax = c.eax + 0x4u;  // 006646A0 add eax, 0x04
        goto loc_006646A7;  // 006646A3 jmp 0x006646A7
    }
    c.eax = 0u;  // 006646A5 xor eax, eax
loc_006646A7:
    c.eax = R32(c.eax);  // 006646A7 mov eax, [eax]
    Push(c, 0xBD492B57u);  // 006646A9 push 0xBD492B57
    Push(c, c.eax);  // 006646AE push eax
    CallAt(c, R32(0x922188u), 0x006646B5);  // 006646AF call [0x00922188]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x68u)));  // 006646B5 mov al, byte ptr [esp+0x68]
    c.esp = c.esp + 0x8u;  // 006646B9 add esp, 0x08
    if ((c.eax & 0xFF) != 0x1u) goto loc_006646F0;  // 006646BE jnz 0x006646F0
    c.eax = R32(0x921F4Cu);  // 006646C0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006646C7 jz 0x006646CE
        c.ecx = c.eax + 0x4u;  // 006646C9 lea ecx, [eax+0x04]
        goto loc_006646D0;  // 006646CC jmp 0x006646D0
    }
    c.ecx = 0u;  // 006646CE xor ecx, ecx
loc_006646D0:
    c.eax = 0x2BE454FBu;  // 006646D0 mov eax, 0x2BE454FB
    Push(c, c.eax);  // 006646D5 push eax
    Push(c, c.ecx);  // 006646D6 push ecx
    c.ecx = R32(c.ecx);  // 006646D7 mov ecx, [ecx]
    c.eax = c.esp;  // 006646D9 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 006646DB mov [esp+0x5C], esp
    W32(c.eax, c.ecx);  // 006646DF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006646E6);  // 006646E1 call 0x0011E570
    Push(c, c.esi);  // 006646E6 push esi
    CallAt(c, R32(0x9224C8u), 0x006646ED);  // 006646E7 call [0x009224C8]
    c.esp = c.esp + 0xCu;  // 006646ED add esp, 0x0C
loc_006646F0:
    c.ebp = R32(c.esp + 0x5Cu);  // 006646F0 mov ebp, [esp+0x5C]
    c.ebx = 0xD8F46512u;  // 006646F4 mov ebx, 0xD8F46512
    c.esp = c.esp;  // 006646F9 lea esp, [esp]
loc_00664700:
    LoadSS(c, 0, R32(0x922EB8u));  // 00664700 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x58u;  // 00664708 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0066470C push edx
    c.eax = c.esp + 0x14u;  // 0066470D lea eax, [esp+0x14]
    Push(c, c.eax);  // 00664711 push eax
    Push(c, c.edi);  // 00664712 push edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00664713 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00664719 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066471F movss [esp+0x24], xmm0
    CallAt(c, R32(0x922620u), 0x0066472B);  // 00664725 call [0x00922620]
    c.ecx = R32(c.esp + 0x1Cu);  // 0066472B mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0066472F mov edx, [esp+0x20]
    LoadSS(c, 0, R32(0x922EB8u));  // 00664733 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x24u);  // 0066473B mov eax, [esp+0x24]
    W32(c.esp + 0x34u, c.ecx);  // 0066473F mov [esp+0x34], ecx
    c.ecx = c.esp + 0x64u;  // 00664743 lea ecx, [esp+0x64]
    W32(c.esp + 0x38u, c.edx);  // 00664747 mov [esp+0x38], edx
    Push(c, c.ecx);  // 0066474B push ecx
    c.edx = c.esp + 0x2Cu;  // 0066474C lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00664750 push edx
    Push(c, c.edi);  // 00664751 push edi
    W32(c.esp + 0x48u, c.eax);  // 00664752 mov [esp+0x48], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00664756 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0066475C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00664762 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0066476E);  // 00664768 call [0x0092261C]
    c.eax = R32(c.esp + 0x34u);  // 0066476E mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00664772 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00664776 mov edx, [esp+0x3C]
    Push(c, c.ebp);  // 0066477A push ebp
    W32(c.esp + 0x50u, c.eax);  // 0066477B mov [esp+0x50], eax
    c.eax = c.esp + 0x44u;  // 0066477F lea eax, [esp+0x44]
    Push(c, c.eax);  // 00664783 push eax
    W32(c.esp + 0x58u, c.ecx);  // 00664784 mov [esp+0x58], ecx
    c.ecx = c.esp + 0x54u;  // 00664788 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0066478C push ecx
    Push(c, 0xD8F46512u);  // 0066478D push 0xD8F46512
    Push(c, c.esi);  // 00664792 push esi
    W32(c.esp + 0x68u, c.edx);  // 00664793 mov [esp+0x68], edx
    CallAt(c, R32(0x9224C0u), 0x0066479D);  // 00664797 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0066479D add esp, 0x2C
    Push(c, c.ebx);  // 006647A0 push ebx
    Push(c, c.ecx);  // 006647A1 push ecx
    c.eax = c.esp;  // 006647A2 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 006647A4 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 006647A8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006647AF);  // 006647AA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006647AF add esp, 0x08
    goto loc_00664700;  // 006647B2 jmp 0x00664700
}

// BroLvl_troina_WaitTillLoop_668910 (00668910): calls Scr_WaitTill, ScriptString_Release; the script interface's 0x922188, 0x922210, 0x922620, 0x92261C, 0x9224C0; a loop; an SEH frame
void BroLvl_troina_WaitTillLoop_668910(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00668910 push 0xFFFFFFFF
    Push(c, 0x3590E2u);  // 00668912 push 0x3590E2
    c.eax = R32(c.fs_base);  // 00668917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066891D push eax
    W32(c.fs_base, c.esp);  // 0066891E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00668925 sub esp, 0x30
    Push(c, c.ebx);  // 00668928 push ebx
    Push(c, c.ebp);  // 00668929 push ebp
    Push(c, c.esi);  // 0066892A push esi
    Push(c, c.edi);  // 0066892B push edi
    c.esi = R32(c.esp + 0x54u);  // 0066892C mov esi, [esp+0x54]
    Push(c, 0x6730AE8u);  // 00668930 push 0x6730AE8
    Push(c, c.esi);  // 00668935 push esi
    W32(c.esp + 0x50u, 0x0u);  // 00668936 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x922188u), 0x00668944);  // 0066893E call [0x00922188]
    c.edi = R32(c.esp + 0x58u);  // 00668944 mov edi, [esp+0x58]
    Push(c, 0x6730AE8u);  // 00668948 push 0x6730AE8
    Push(c, c.edi);  // 0066894D push edi
    CallAt(c, R32(0x922188u), 0x00668954);  // 0066894E call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 00668954 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 00668959 add esp, 0x10
    if (c.eax != 0) {  // 0066895E jz 0x00668965
        c.eax = c.eax + 0x4u;  // 00668960 add eax, 0x04
        goto loc_00668967;  // 00668963 jmp 0x00668967
    }
    c.eax = 0u;  // 00668965 xor eax, eax
loc_00668967:
    c.eax = R32(c.eax);  // 00668967 mov eax, [eax]
    Push(c, 0xE4453987u);  // 00668969 push 0xE4453987
    Push(c, c.eax);  // 0066896E push eax
    CallAt(c, R32(0x922188u), 0x00668975);  // 0066896F call [0x00922188]
    Push(c, c.esi);  // 00668975 push esi
    CallAt(c, R32(0x922210u), 0x0066897C);  // 00668976 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0066897C add esp, 0x0C
    if (c.eax == 0) goto loc_00668A51;  // 00668981 jz 0x00668A51
    c.ebp = R32(c.esp + 0x5Cu);  // 00668987 mov ebp, [esp+0x5C]
    c.ebx = 0xD8F46512u;  // 0066898B mov ebx, 0xD8F46512
loc_00668990:
    LoadSS(c, 0, R32(0x922EB8u));  // 00668990 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x58u;  // 00668998 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0066899C push eax
    c.ecx = c.esp + 0x14u;  // 0066899D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006689A1 push ecx
    Push(c, c.edi);  // 006689A2 push edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006689A3 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006689A9 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006689AF movss [esp+0x24], xmm0
    CallAt(c, R32(0x922620u), 0x006689BB);  // 006689B5 call [0x00922620]
    c.edx = R32(c.esp + 0x1Cu);  // 006689BB mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 006689BF mov eax, [esp+0x20]
    LoadSS(c, 0, R32(0x922EB8u));  // 006689C3 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x24u);  // 006689CB mov ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.edx);  // 006689CF mov [esp+0x34], edx
    c.edx = c.esp + 0x64u;  // 006689D3 lea edx, [esp+0x64]
    W32(c.esp + 0x38u, c.eax);  // 006689D7 mov [esp+0x38], eax
    Push(c, c.edx);  // 006689DB push edx
    c.eax = c.esp + 0x2Cu;  // 006689DC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006689E0 push eax
    Push(c, c.edi);  // 006689E1 push edi
    W32(c.esp + 0x48u, c.ecx);  // 006689E2 mov [esp+0x48], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006689E6 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006689EC movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006689F2 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x006689FE);  // 006689F8 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 006689FE mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00668A02 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00668A06 mov eax, [esp+0x3C]
    Push(c, c.ebp);  // 00668A0A push ebp
    W32(c.esp + 0x50u, c.ecx);  // 00668A0B mov [esp+0x50], ecx
    c.ecx = c.esp + 0x44u;  // 00668A0F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00668A13 push ecx
    W32(c.esp + 0x58u, c.edx);  // 00668A14 mov [esp+0x58], edx
    c.edx = c.esp + 0x54u;  // 00668A18 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00668A1C push edx
    Push(c, 0xD8F46512u);  // 00668A1D push 0xD8F46512
    Push(c, c.esi);  // 00668A22 push esi
    W32(c.esp + 0x68u, c.eax);  // 00668A23 mov [esp+0x68], eax
    CallAt(c, R32(0x9224C0u), 0x00668A2D);  // 00668A27 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00668A2D add esp, 0x2C
    Push(c, c.ebx);  // 00668A30 push ebx
    Push(c, c.ecx);  // 00668A31 push ecx
    c.eax = c.esp;  // 00668A32 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00668A34 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 00668A38 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00668A3F);  // 00668A3A call 0x0011E570
    Push(c, c.esi);  // 00668A3F push esi
    CallAt(c, R32(0x922210u), 0x00668A46);  // 00668A40 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 00668A46 add esp, 0x0C
    if (c.eax != 0) goto loc_00668990;  // 00668A4B jnz 0x00668990
loc_00668A51:
    c.ecx = c.esp + 0x58u;  // 00668A51 lea ecx, [esp+0x58]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00668A55 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00668A62);  // 00668A5D call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 00668A62 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 00668A66 pop edi
    c.esi = Pop(c);  // 00668A67 pop esi
    c.ebp = Pop(c);  // 00668A68 pop ebp
    W32(c.fs_base, c.ecx);  // 00668A69 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00668A70 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00668A71 add esp, 0x3C
    return Ret(c);  // 00668A74 ret
}

// BroLvl_troina_WaitTill_66F1B0 (0066F1B0): calls Scr_AddThreadImport, Scr_WaitTill; the script interface's 0x922BA0, 0x922B20, 0x9224C0, 0x9221A4
void BroLvl_troina_WaitTill_66F1B0(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 0066F1B0 sub esp, 0x30
    c.eax = R32(0x921F4Cu);  // 0066F1B3 mov eax, [0x00921F4C]
    Push(c, c.esi);  // 0066F1B8 push esi
    c.esi = R32(c.eax + 0x8E8u);  // 0066F1B9 mov esi, [eax+0x8E8]
    Push(c, c.edi);  // 0066F1BF push edi
    Push(c, c.ecx);  // 0066F1C0 push ecx
    c.eax = c.esp;  // 0066F1C1 mov eax, esp
    Push(c, 0x663BB0u);  // 0066F1C3 push 0x663BB0
    Push(c, 0x0u);  // 0066F1C8 push 0x00
    Push(c, 0x0u);  // 0066F1CA push 0x00
    Push(c, 0x0u);  // 0066F1CC push 0x00
    Push(c, 0x0u);  // 0066F1CE push 0x00
    W32(c.eax, c.esi);  // 0066F1D0 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0066F1D7);  // 0066F1D2 call 0x0011A910
    c.edi = R32(0x8CA4ECu);  // 0066F1D7 mov edi, [0x008CA4EC]
    c.ecx = c.esp + 0x38u;  // 0066F1DD lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0066F1E1 push esi
    Push(c, c.ecx);  // 0066F1E2 push ecx
    CallAt(c, R32(0x922BA0u), 0x0066F1E9);  // 0066F1E3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0066F1E9 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0066F1EB mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0066F1EF mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0066F1F2 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0066F1F6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 0066F1F9 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 0066F1FD push esi
    Push(c, c.eax);  // 0066F1FE push eax
    W32(c.esp + 0x38u, c.edx);  // 0066F1FF mov [esp+0x38], edx
    CallAt(c, R32(0x922B20u), 0x0066F209);  // 0066F203 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0066F209 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0066F20B mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0066F20F mov edx, [eax+0x04]
    Push(c, c.edi);  // 0066F212 push edi
    W32(c.esp + 0x44u, c.edx);  // 0066F213 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0066F217 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 0066F21A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0066F21E push ecx
    c.edx = c.esp + 0x44u;  // 0066F21F lea edx, [esp+0x44]
    Push(c, c.edx);  // 0066F223 push edx
    Push(c, 0xD8F46512u);  // 0066F224 push 0xD8F46512
    Push(c, c.esi);  // 0066F229 push esi
    W32(c.esp + 0x58u, c.eax);  // 0066F22A mov [esp+0x58], eax
    CallAt(c, R32(0x9224C0u), 0x0066F234);  // 0066F22E call [0x009224C0]
    c.esp = c.esp + 0x3Cu;  // 0066F234 add esp, 0x3C
    c.eax = 0xD8F46512u;  // 0066F237 mov eax, 0xD8F46512
    Push(c, c.eax);  // 0066F23C push eax
    Push(c, c.ecx);  // 0066F23D push ecx
    c.eax = c.esp;  // 0066F23E mov eax, esp
    W32(c.eax, c.esi);  // 0066F240 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0066F247);  // 0066F242 call 0x0011E570
    c.edi = R32(0x8CA4F8u);  // 0066F247 mov edi, [0x008CA4F8]
    c.eax = c.esp + 0x34u;  // 0066F24D lea eax, [esp+0x34]
    Push(c, c.esi);  // 0066F251 push esi
    Push(c, c.eax);  // 0066F252 push eax
    CallAt(c, R32(0x922BA0u), 0x0066F259);  // 0066F253 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0066F259 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0066F25B mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0066F25F mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0066F262 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0066F266 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0066F269 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 0066F26D push esi
    Push(c, c.ecx);  // 0066F26E push ecx
    W32(c.esp + 0x34u, c.eax);  // 0066F26F mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x0066F279);  // 0066F273 call [0x00922B20]
    c.edx = R32(c.eax);  // 0066F279 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0066F27B mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0066F27F mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0066F282 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0066F286 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0066F289 push edi
    c.eax = c.esp + 0x30u;  // 0066F28A lea eax, [esp+0x30]
    Push(c, c.eax);  // 0066F28E push eax
    c.ecx = c.esp + 0x28u;  // 0066F28F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0066F293 push ecx
    Push(c, 0xD8F46512u);  // 0066F294 push 0xD8F46512
    Push(c, c.esi);  // 0066F299 push esi
    W32(c.esp + 0x3Cu, c.edx);  // 0066F29A mov [esp+0x3C], edx
    CallAt(c, R32(0x9224C0u), 0x0066F2A4);  // 0066F29E call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0066F2A4 add esp, 0x2C
    c.eax = 0xD8F46512u;  // 0066F2A7 mov eax, 0xD8F46512
    Push(c, c.eax);  // 0066F2AC push eax
    Push(c, c.ecx);  // 0066F2AD push ecx
    c.eax = c.esp;  // 0066F2AE mov eax, esp
    W32(c.eax, c.esi);  // 0066F2B0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0066F2B7);  // 0066F2B2 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 0066F2B7 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0066F2BC add esp, 0x08
    if (c.eax != 0) {  // 0066F2C1 jz 0x0066F2C8
        c.eax = c.eax + 0x4u;  // 0066F2C3 add eax, 0x04
        goto loc_0066F2CA;  // 0066F2C6 jmp 0x0066F2CA
    }
    c.eax = 0u;  // 0066F2C8 xor eax, eax
loc_0066F2CA:
    c.edx = R32(c.eax);  // 0066F2CA mov edx, [eax]
    Push(c, 0xA2CE57Bu);  // 0066F2CC push 0xA2CE57B
    Push(c, c.edx);  // 0066F2D1 push edx
    CallAt(c, R32(0x9221A4u), 0x0066F2D8);  // 0066F2D2 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0066F2D8 add esp, 0x08
    c.edi = Pop(c);  // 0066F2DB pop edi
    c.esi = Pop(c);  // 0066F2DC pop esi
    c.esp = c.esp + 0x30u;  // 0066F2DD add esp, 0x30
    return Ret(c);  // 0066F2E0 ret
}

// BroLvl_troina_RunOnLoop_675BBA (00675BBA): a piece of FUN_00675b90 (+0x2A); calls DynArray_Resize, Scr_StartThread_ent_vec_vec_f_TROINA, FUN_0066e3d0; the script interface's 0x922210; a loop
void BroLvl_troina_RunOnLoop_675BBA(X86Context& c) {
    c.ebx = c.ebx;  // 00675BBA lea ebx, [ebx]
loc_00675BC0:
    c.ebx = c.eax + 0x930u;  // 00675BC0 lea ebx, [eax+0x930]
    if (c.esi >= R32(c.ebx + 0x8u)) {  // 00675BC9 jb 0x00675BDA
        c.eax = c.esi + 0x4u;  // 00675BCB lea eax, [esi+0x04]
        Push(c, c.eax);  // 00675BCE push eax
        c.ecx = c.esi + 0x1u;  // 00675BCF lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00675BD2 push ecx
        c.ecx = c.ebx;  // 00675BD3 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00675BDA);  // 00675BD5 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00675BDA mov eax, [ebx]
    c.edi = c.esi * 4;  // 00675BDC lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 00675BE3 add eax, edi
    c.eax = R32(c.eax);  // 00675BE5 mov eax, [eax]
    Push(c, c.eax);  // 00675BE7 push eax
    CallAt(c, R32(0x922210u), 0x00675BEE);  // 00675BE8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00675BEE add esp, 0x04
    if (c.eax != 0) {  // 00675BF3 jz 0x00675C4E
        c.ebx = R32(0x921F4Cu);  // 00675BF5 mov ebx, [0x00921F4C]
        c.eax = R32(c.ebx + 0x938u);  // 00675BFB mov eax, [ebx+0x938]
        c.ebx = c.ebx + 0x930u;  // 00675C01 add ebx, 0x930
        if (c.esi >= c.eax) {  // 00675C09 jb 0x00675C1A
            c.edx = c.esi + 0x4u;  // 00675C0B lea edx, [esi+0x04]
            Push(c, c.edx);  // 00675C0E push edx
            c.eax = c.esi + 0x1u;  // 00675C0F lea eax, [esi+0x01]
            Push(c, c.eax);  // 00675C12 push eax
            c.ecx = c.ebx;  // 00675C13 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x00675C1A);  // 00675C15 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 00675C1A mov eax, [ebx]
        c.ecx = c.esp + 0xCu;  // 00675C1C lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00675C20 push ecx
        c.edx = c.esp + 0x2Cu;  // 00675C21 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00675C25 push edx
        c.edx = R32(c.eax + c.edi * 1);  // 00675C26 mov edx, [eax+edi*1]
        c.ecx = c.esp + 0x24u;  // 00675C29 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00675C2D push ecx
        Push(c, c.ecx);  // 00675C2E push ecx
        c.ecx = c.esp;  // 00675C2F mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00675C31 mov [esp+0x20], esp
        Push(c, 0x66E3D0u);  // 00675C35 push 0x66E3D0
        Push(c, 0x0u);  // 00675C3A push 0x00
        Push(c, 0x0u);  // 00675C3C push 0x00
        c.eax = c.eax + c.edi;  // 00675C3E add eax, edi
        Push(c, 0x0u);  // 00675C40 push 0x00
        Push(c, 0x0u);  // 00675C42 push 0x00
        W32(c.ecx, c.edx);  // 00675C44 mov [ecx], edx
        CallAt(c, 0x00690B90, 0x00675C4B);  // 00675C46 call 0x00690B90
        c.esp = c.esp + 0x24u;  // 00675C4B add esp, 0x24
    }
    c.eax = R32(0x921F4Cu);  // 00675C4E mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x938u);  // 00675C53 mov ecx, [eax+0x938]
    c.esi = c.esi + 1u;  // 00675C59 inc esi
    c.edx = 0u;  // 00675C5A xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00675C5E setl dl
    W32(c.esp + 0xCu, c.esi);  // 00675C61 mov [esp+0x0C], esi
    c.ecx = c.edx;  // 00675C65 mov ecx, edx
    if (c.ecx != 0) goto loc_00675BC0;  // 00675C69 jnz 0x00675BC0
    c.edx = R32(c.esp + 0x2Cu);  // 00675C6F mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 00675C73 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00675C74 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00675C78 mov eax, esp
    W32(c.eax, 0x0u);  // 00675C7A mov dword ptr [eax], 0x00
    W32(c.esp + 0x14u, c.esp);  // 00675C80 mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 00675C84 sub esp, 0x0C
    c.eax = c.esp;  // 00675C87 mov eax, esp
    W32(c.eax, c.ecx);  // 00675C89 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00675C8B mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 00675C8F mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00675C92 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x2Cu);  // 00675C95 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 00675C99 mov ecx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 00675C9D sub esp, 0x0C
    c.edx = c.esp;  // 00675CA0 mov edx, esp
    W32(c.edx, c.eax);  // 00675CA2 mov [edx], eax
    c.eax = R32(c.esp + 0x40u);  // 00675CA4 mov eax, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 00675CA8 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00675CAB push ecx
    c.ecx = R32(0x921F4Cu);  // 00675CAC mov ecx, [0x00921F4C]
    W32(c.edx + 0x8u, c.eax);  // 00675CB2 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 00675CB5 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 00675CBB mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00675CBD mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 00675CC1 mov [eax], edx
    CallAt(c, 0x0066E3D0, 0x00675CC8);  // 00675CC3 call 0x0066E3D0
    c.esp = c.esp + 0x20u;  // 00675CC8 add esp, 0x20
    c.edi = Pop(c);  // 00675CCB pop edi
    c.esi = Pop(c);  // 00675CCC pop esi
    c.ebx = Pop(c);  // 00675CCD pop ebx
    c.esp = c.esp + 0x8u;  // 00675CCE add esp, 0x08
    return Ret(c);  // 00675CD1 ret
}

// BroLvl_troina_WaitLoop_67A560 (0067A560): calls Scr_GetArgStrings, PtrVector_Assign_PROLOGUE_45C270, BroLvl_troina_CountAliveSentients, Scr_Wait, Scr_HashScriptString, Scr_Free, ScriptString_Release; the script interface's 0x9221A4; a loop; an SEH frame
void BroLvl_troina_WaitLoop_67A560(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0067A560 push 0xFFFFFFFF
    Push(c, 0x35A381u);  // 0067A562 push 0x35A381
    c.eax = R32(c.fs_base);  // 0067A567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067A56D push eax
    W32(c.fs_base, c.esp);  // 0067A56E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0067A575 sub esp, 0x14
    Push(c, c.ebx);  // 0067A578 push ebx
    Push(c, c.esi);  // 0067A579 push esi
    c.ebx = 0u;  // 0067A57A xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 0067A57C mov [esp+0x24], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0067A580 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0067A584 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0067A588 mov [esp+0x18], ebx
    Push(c, c.ebx);  // 0067A58C push ebx
    c.ecx = c.esp + 0x14u;  // 0067A58D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0067A591 push ecx
    c.eax = 0x2D36ED4Eu;  // 0067A592 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067A597 push eax
    c.edx = c.esp + 0x3Cu;  // 0067A598 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0067A59C push edx
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 0067A59D mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011F5D0, 0x0067A5A7);  // 0067A5A2 call 0x0011F5D0
    c.eax = R32(c.esp + 0x24u);  // 0067A5A7 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0067A5AB add esp, 0x10
    if (c.eax == c.ebx) goto loc_0067A5FC;  // 0067A5B0 jz 0x0067A5FC
    c.esi = R32(c.esp + 0x34u);  // 0067A5B2 mov esi, [esp+0x34]
loc_0067A5B6:
    c.esp = c.esp - 0xCu;  // 0067A5B6 sub esp, 0x0C
    c.ecx = c.esp;  // 0067A5B9 mov ecx, esp
    c.eax = c.esp + 0x1Cu;  // 0067A5BB lea eax, [esp+0x1C]
    W32(c.esp + 0x14u, c.esp);  // 0067A5BF mov [esp+0x14], esp
    Push(c, c.eax);  // 0067A5C3 push eax
    W32(c.ecx, c.ebx);  // 0067A5C4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0067A5C6 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0067A5C9 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0067A5D1);  // 0067A5CC call 0x0045C270
    c.ecx = c.esp + 0x18u;  // 0067A5D1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067A5D5 push ecx
    CallAt(c, 0x00675620, 0x0067A5DB);  // 0067A5D6 call 0x00675620
    c.eax = R32(c.eax);  // 0067A5DB mov eax, [eax]
    c.edx = 0u;  // 0067A5DD xor edx, edx
    c.esp = c.esp + 0x10u;  // 0067A5DF add esp, 0x10
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 0067A5E4 setl dl
    c.eax = c.edx;  // 0067A5E7 mov eax, edx
    if (c.eax != c.ebx) goto loc_0067A5FC;  // 0067A5EB jnz 0x0067A5FC
    Push(c, 0x3F800000u);  // 0067A5ED push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0067A5F7);  // 0067A5F2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067A5F7 add esp, 0x04
    goto loc_0067A5B6;  // 0067A5FA jmp 0x0067A5B6
loc_0067A5FC:
    c.eax = R32(0x921F4Cu);  // 0067A5FC mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0067A603 jz 0x0067A60A
        c.esi = c.eax + 0x4u;  // 0067A605 lea esi, [eax+0x04]
        goto loc_0067A60C;  // 0067A608 jmp 0x0067A60C
    }
    c.esi = 0u;  // 0067A60A xor esi, esi
loc_0067A60C:
    c.eax = c.esp + 0x38u;  // 0067A60C lea eax, [esp+0x38]
    Push(c, c.eax);  // 0067A610 push eax
    c.ecx = c.esp + 0x10u;  // 0067A611 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0067A615 push ecx
    CallAt(c, 0x0011D8B0, 0x0067A61B);  // 0067A616 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0067A61B mov eax, [eax]
    c.ecx = R32(c.esi);  // 0067A61D mov ecx, [esi]
    Push(c, c.eax);  // 0067A61F push eax
    Push(c, c.ecx);  // 0067A620 push ecx
    CallAt(c, R32(0x9221A4u), 0x0067A627);  // 0067A621 call [0x009221A4]
    c.eax = R32(c.esp + 0x20u);  // 0067A627 mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 0067A62B add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0067A630 mov byte ptr [esp+0x24], 0x01
    if (ua != ub) {  // 0067A635 jz 0x0067A640
        Push(c, c.eax);  // 0067A637 push eax
        CallAt(c, 0x002F5E10, 0x0067A63D);  // 0067A638 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0067A63D add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 0067A640 lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0067A644 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0067A64D);  // 0067A648 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 0067A64D lea ecx, [esp+0x38]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0067A651 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067A65E);  // 0067A659 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0067A65E mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 0067A662 pop esi
    W32(c.fs_base, c.ecx);  // 0067A663 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067A66A pop ebx
    c.esp = c.esp + 0x20u;  // 0067A66B add esp, 0x20
    return Ret(c);  // 0067A66E ret
}

// BroLvl_troina_WaitFrames_67CA80 (0067CA80): the texts targetname; calls ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText, Scr_WaitFrames; the script interface's 0x922210, 0x9221CC, 0x922DF4, 0x922D14, 0x922688, 0x922928, 0x92216C; an SEH frame
void BroLvl_troina_WaitFrames_67CA80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0067CA80 push 0xFFFFFFFF
    Push(c, 0x35A67Du);  // 0067CA82 push 0x35A67D
    c.eax = R32(c.fs_base);  // 0067CA87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067CA8D push eax
    W32(c.fs_base, c.esp);  // 0067CA8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0067CA95 sub esp, 0x10
    Push(c, c.ebx);  // 0067CA98 push ebx
    c.ebx = 0u;  // 0067CA99 xor ebx, ebx
    Push(c, c.esi);  // 0067CA9B push esi
    W32(c.esp + 0x14u, c.ebx);  // 0067CA9C mov [esp+0x14], ebx
    c.esi = R32(c.esp + 0x28u);  // 0067CAA0 mov esi, [esp+0x28]
    Push(c, c.esi);  // 0067CAA4 push esi
    CallAt(c, R32(0x922210u), 0x0067CAAB);  // 0067CAA5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067CAAB add esp, 0x04
    if (c.eax != 0) {  // 0067CAB0 jz 0x0067CACE
        c.eax = c.esp + 0x10u;  // 0067CAB2 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0067CAB6 push eax
        c.ecx = c.esp + 0x2Cu;  // 0067CAB7 lea ecx, [esp+0x2C]
        CallAt(c, 0x00119E50, 0x0067CAC0);  // 0067CABB call 0x00119E50
        ua = R32(c.eax); ub = 0x0u;
        c.ebx = 0x1u;  // 0067CAC3 mov ebx, 0x01
        W8(c.esp + 0xBu, uint8_t((c.ebx & 0xFF)));  // 0067CAC8 mov byte ptr [esp+0x0B], bl
        if (ua != ub) goto loc_0067CAD3;  // 0067CACC jnz 0x0067CAD3
    }
    W8(c.esp + 0xBu, uint8_t(0x0u));  // 0067CACE mov byte ptr [esp+0x0B], 0x00
loc_0067CAD3:
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 0067CAD6 jz 0x0067CAE1
        c.ecx = c.esp + 0x10u;  // 0067CAD8 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x0067CAE1);  // 0067CADC call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBu)));  // 0067CAE1 mov al, byte ptr [esp+0x0B]
    if ((c.eax & 0xFF) == 0) goto loc_0067CBC6;  // 0067CAE7 jz 0x0067CBC6
    Push(c, 0x82DDA8u);  // 0067CAED push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0067CAF2 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 0067CAF6 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011EB50, 0x0067CB03);  // 0067CAFE call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0067CB03 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0067CB07 push ecx
    c.ecx = c.esp + 0x2Cu;  // 0067CB08 lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, 0x0u);  // 0067CB0C mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x00119E50, 0x0067CB19);  // 0067CB14 call 0x00119E50
    Push(c, 0x0u);  // 0067CB19 push 0x00
    Push(c, 0x0u);  // 0067CB1B push 0x00
    c.edx = c.esp + 0x18u;  // 0067CB1D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0067CB21 push edx
    Push(c, c.eax);  // 0067CB22 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0067CB23 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221CCu), 0x0067CB2E);  // 0067CB28 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0067CB2E add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0067CB34 jnz 0x0067CB38
        c.eax = 0u;  // 0067CB36 xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 0067CB38 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 0067CB3C mov [esp+0x0C], eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0067CB40 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0067CB4A);  // 0067CB45 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067CB4A lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0067CB4E mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067CB5B);  // 0067CB56 call 0x0011D640
    c.eax = R32(c.esp + 0xCu);  // 0067CB5B mov eax, [esp+0x0C]
    if (c.eax == 0) goto loc_0067CBC6;  // 0067CB61 jz 0x0067CBC6
    if (c.eax == 0xFFFFFFFFu) goto loc_0067CBC6;  // 0067CB66 jz 0x0067CBC6
    Push(c, 0x42800000u);  // 0067CB68 push 0x42800000
    Push(c, c.esi);  // 0067CB6D push esi
    CallAt(c, R32(0x922DF4u), 0x0067CB74);  // 0067CB6E call [0x00922DF4]
    Push(c, 0x1u);  // 0067CB74 push 0x01
    Push(c, c.esi);  // 0067CB76 push esi
    CallAt(c, R32(0x922D14u), 0x0067CB7D);  // 0067CB77 call [0x00922D14]
    Push(c, 0x0u);  // 0067CB7D push 0x00
    CallAt(c, 0x0011E540, 0x0067CB84);  // 0067CB7F call 0x0011E540
    c.eax = c.esp + 0x20u;  // 0067CB84 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0067CB88 push eax
    Push(c, c.esi);  // 0067CB89 push esi
    CallAt(c, R32(0x922688u), 0x0067CB90);  // 0067CB8A call [0x00922688]
    Push(c, 0xCu);  // 0067CB90 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067CB98);  // 0067CB92 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0067CB98 add esp, 0x20
    if (c.eax != 0) {  // 0067CB9D jz 0x0067CBB1
        W32(c.eax, 0x7F5BA0u);  // 0067CB9F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6798B0u);  // 0067CBA5 mov dword ptr [eax+0x04], 0x6798B0
        W32(c.eax + 0x8u, c.esi);  // 0067CBAC mov [eax+0x08], esi
        goto loc_0067CBB3;  // 0067CBAF jmp 0x0067CBB3
    }
    c.eax = 0u;  // 0067CBB1 xor eax, eax
loc_0067CBB3:
    Push(c, 0x0u);  // 0067CBB3 push 0x00
    Push(c, c.eax);  // 0067CBB5 push eax
    Push(c, c.esi);  // 0067CBB6 push esi
    Push(c, 0x0u);  // 0067CBB7 push 0x00
    Push(c, 0x0u);  // 0067CBB9 push 0x00
    Push(c, 0x0u);  // 0067CBBB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067CBC3);  // 0067CBBD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0067CBC3 add esp, 0x18
loc_0067CBC6:
    c.ecx = R32(c.esp + 0x18u);  // 0067CBC6 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 0067CBCA pop esi
    c.ebx = Pop(c);  // 0067CBCB pop ebx
    W32(c.fs_base, c.ecx);  // 0067CBCC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0067CBD3 add esp, 0x1C
    return Ret(c);  // 0067CBD6 ret
}

// BroLvl_troina_Event1Shermans_WaitTill_68EFF0 (0068EFF0): the texts targetname, event1_shermans_path_a, GEN_SIT_RMCALL_12; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x9221D0, 0x92287C, 0x922880, 0x922890, 0x922928, 0x92216C, 0x92220C; an SEH frame
void BroLvl_troina_Event1Shermans_WaitTill_68EFF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0068EFF0 push 0xFFFFFFFF
    Push(c, 0x35B399u);  // 0068EFF2 push 0x35B399
    c.eax = R32(c.fs_base);  // 0068EFF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068EFFD push eax
    W32(c.fs_base, c.esp);  // 0068EFFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0068F005 sub esp, 0x10
    Push(c, c.esi);  // 0068F008 push esi
    Push(c, 0x82DDA8u);  // 0068F009 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0068F00E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0068F017);  // 0068F012 call 0x0011EB50
    Push(c, 0x815990u);  // 0068F017 push 0x815990
    c.ecx = c.esp + 0x8u;  // 0068F01C lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0x0u);  // 0068F020 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x0068F02D);  // 0068F028 call 0x0011EB50
    Push(c, 0x0u);  // 0068F02D push 0x00
    Push(c, 0x0u);  // 0068F02F push 0x00
    c.eax = c.esp + 0x10u;  // 0068F031 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0068F035 push eax
    c.ecx = c.esp + 0x10u;  // 0068F036 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0068F03A push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0068F03B mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221D0u), 0x0068F046);  // 0068F040 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0068F046 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0068F049 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, c.eax);  // 0068F04D mov [esp+0x10], eax
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0068F051 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0068F05B);  // 0068F056 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0068F05B lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0068F05F mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0068F06C);  // 0068F067 call 0x0011D640
    c.esi = R32(c.esp + 0x24u);  // 0068F06C mov esi, [esp+0x24]
    c.edx = c.esp + 0x10u;  // 0068F070 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0068F074 push edx
    Push(c, c.esi);  // 0068F075 push esi
    CallAt(c, R32(0x92287Cu), 0x0068F07C);  // 0068F076 call [0x0092287C]
    Push(c, c.esi);  // 0068F07C push esi
    CallAt(c, R32(0x922880u), 0x0068F083);  // 0068F07D call [0x00922880]
    Push(c, 0x41F00000u);  // 0068F083 push 0x41F00000
    Push(c, 0x40DE6666u);  // 0068F088 push 0x40DE6666
    Push(c, c.esi);  // 0068F08D push esi
    CallAt(c, R32(0x922890u), 0x0068F094);  // 0068F08E call [0x00922890]
    c.eax = R32(0x921F4Cu);  // 0068F094 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068F099 add esp, 0x18
    if (c.eax != 0) {  // 0068F09E jz 0x0068F0A5
        c.ecx = c.eax + 0x4u;  // 0068F0A0 lea ecx, [eax+0x04]
        goto loc_0068F0A7;  // 0068F0A3 jmp 0x0068F0A7
    }
    c.ecx = 0u;  // 0068F0A5 xor ecx, ecx
loc_0068F0A7:
    c.eax = 0xC40EBC9Fu;  // 0068F0A7 mov eax, 0xC40EBC9F
    Push(c, c.eax);  // 0068F0AC push eax
    Push(c, c.ecx);  // 0068F0AD push ecx
    c.ecx = R32(c.ecx);  // 0068F0AE mov ecx, [ecx]
    c.eax = c.esp;  // 0068F0B0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0068F0B2 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0068F0B6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0068F0BD);  // 0068F0B8 call 0x0011E570
    Push(c, 0x41F80000u);  // 0068F0BD push 0x41F80000
    CallAt(c, 0x0011E4F0, 0x0068F0C7);  // 0068F0C2 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068F0C7 mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 0068F0CC add esp, 0x0C
    if (c.eax != 0) {  // 0068F0D1 jz 0x0068F0D8
        c.eax = c.eax + 0x4u;  // 0068F0D3 add eax, 0x04
        goto loc_0068F0DA;  // 0068F0D6 jmp 0x0068F0DA
    }
    c.eax = 0u;  // 0068F0D8 xor eax, eax
loc_0068F0DA:
    c.esi = R32(c.eax);  // 0068F0DA mov esi, [eax]
    Push(c, 0xCu);  // 0068F0DC push 0x0C
    CallAt(c, R32(0x922928u), 0x0068F0E4);  // 0068F0DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068F0E4 add esp, 0x04
    if (c.eax != 0) {  // 0068F0E9 jz 0x0068F0FD
        W32(c.eax, 0x7F5BA0u);  // 0068F0EB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68E540u);  // 0068F0F1 mov dword ptr [eax+0x04], 0x68E540
        W32(c.eax + 0x8u, c.esi);  // 0068F0F8 mov [eax+0x08], esi
        goto loc_0068F0FF;  // 0068F0FB jmp 0x0068F0FF
    }
    c.eax = 0u;  // 0068F0FD xor eax, eax
loc_0068F0FF:
    Push(c, 0x0u);  // 0068F0FF push 0x00
    Push(c, c.eax);  // 0068F101 push eax
    Push(c, c.esi);  // 0068F102 push esi
    Push(c, 0x0u);  // 0068F103 push 0x00
    Push(c, 0x0u);  // 0068F105 push 0x00
    Push(c, 0x0u);  // 0068F107 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068F10F);  // 0068F109 call [0x0092216C]
    Push(c, 0x3E800000u);  // 0068F10F push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0068F119);  // 0068F114 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0068F119 add esp, 0x1C
    Push(c, 0x81597Cu);  // 0068F11C push 0x81597C
    c.ecx = c.esp + 0x10u;  // 0068F121 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068F12A);  // 0068F125 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0068F12A mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 0068F130 mov eax, [edx+0x900]
    Push(c, 0x0u);  // 0068F136 push 0x00
    Push(c, 0x3A873F32u);  // 0068F138 push 0x3A873F32
    c.ecx = c.esp + 0x14u;  // 0068F13D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0068F141 push ecx
    Push(c, c.eax);  // 0068F142 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 0068F143 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x92220Cu), 0x0068F151);  // 0068F14B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0068F151 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0068F154 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0068F158 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0068F165);  // 0068F160 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0068F165 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0068F169 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0068F170 pop esi
    c.esp = c.esp + 0x1Cu;  // 0068F171 add esp, 0x1C
    return Ret(c);  // 0068F174 ret
}

// BroLvl_troina_WaitTill_670DF0 (00670DF0): calls Scr_AddThreadImport, Scr_WaitTill; the script interface's 0x922BA0, 0x922B20, 0x9224C0, 0x9221A4 (the same code as BroLvl_troina_WaitTill_66F1B0, 0x0066F1B0, of TROINA)
void BroLvl_troina_WaitTill_670DF0(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 00670DF0 sub esp, 0x30
    c.eax = R32(0x921F4Cu);  // 00670DF3 mov eax, [0x00921F4C]
    Push(c, c.esi);  // 00670DF8 push esi
    c.esi = R32(c.eax + 0x8E8u);  // 00670DF9 mov esi, [eax+0x8E8]
    Push(c, c.edi);  // 00670DFF push edi
    Push(c, c.ecx);  // 00670E00 push ecx
    c.eax = c.esp;  // 00670E01 mov eax, esp
    Push(c, 0x663BB0u);  // 00670E03 push 0x663BB0
    Push(c, 0x0u);  // 00670E08 push 0x00
    Push(c, 0x0u);  // 00670E0A push 0x00
    Push(c, 0x0u);  // 00670E0C push 0x00
    Push(c, 0x0u);  // 00670E0E push 0x00
    W32(c.eax, c.esi);  // 00670E10 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00670E17);  // 00670E12 call 0x0011A910
    c.edi = R32(0x8CA4E0u);  // 00670E17 mov edi, [0x008CA4E0]
    c.ecx = c.esp + 0x38u;  // 00670E1D lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00670E21 push esi
    Push(c, c.ecx);  // 00670E22 push ecx
    CallAt(c, R32(0x922BA0u), 0x00670E29);  // 00670E23 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00670E29 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00670E2B mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00670E2F mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00670E32 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00670E36 mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 00670E39 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 00670E3D push esi
    Push(c, c.eax);  // 00670E3E push eax
    W32(c.esp + 0x38u, c.edx);  // 00670E3F mov [esp+0x38], edx
    CallAt(c, R32(0x922B20u), 0x00670E49);  // 00670E43 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00670E49 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00670E4B mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00670E4F mov edx, [eax+0x04]
    Push(c, c.edi);  // 00670E52 push edi
    W32(c.esp + 0x44u, c.edx);  // 00670E53 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00670E57 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 00670E5A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00670E5E push ecx
    c.edx = c.esp + 0x44u;  // 00670E5F lea edx, [esp+0x44]
    Push(c, c.edx);  // 00670E63 push edx
    Push(c, 0xD8F46512u);  // 00670E64 push 0xD8F46512
    Push(c, c.esi);  // 00670E69 push esi
    W32(c.esp + 0x58u, c.eax);  // 00670E6A mov [esp+0x58], eax
    CallAt(c, R32(0x9224C0u), 0x00670E74);  // 00670E6E call [0x009224C0]
    c.esp = c.esp + 0x3Cu;  // 00670E74 add esp, 0x3C
    c.eax = 0xD8F46512u;  // 00670E77 mov eax, 0xD8F46512
    Push(c, c.eax);  // 00670E7C push eax
    Push(c, c.ecx);  // 00670E7D push ecx
    c.eax = c.esp;  // 00670E7E mov eax, esp
    W32(c.eax, c.esi);  // 00670E80 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00670E87);  // 00670E82 call 0x0011E570
    c.edi = R32(0x8CA4D4u);  // 00670E87 mov edi, [0x008CA4D4]
    c.eax = c.esp + 0x34u;  // 00670E8D lea eax, [esp+0x34]
    Push(c, c.esi);  // 00670E91 push esi
    Push(c, c.eax);  // 00670E92 push eax
    CallAt(c, R32(0x922BA0u), 0x00670E99);  // 00670E93 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00670E99 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00670E9B mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00670E9F mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00670EA2 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00670EA6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 00670EA9 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 00670EAD push esi
    Push(c, c.ecx);  // 00670EAE push ecx
    W32(c.esp + 0x34u, c.eax);  // 00670EAF mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x00670EB9);  // 00670EB3 call [0x00922B20]
    c.edx = R32(c.eax);  // 00670EB9 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 00670EBB mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 00670EBF mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00670EC2 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00670EC6 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00670EC9 push edi
    c.eax = c.esp + 0x30u;  // 00670ECA lea eax, [esp+0x30]
    Push(c, c.eax);  // 00670ECE push eax
    c.ecx = c.esp + 0x28u;  // 00670ECF lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00670ED3 push ecx
    Push(c, 0xD8F46512u);  // 00670ED4 push 0xD8F46512
    Push(c, c.esi);  // 00670ED9 push esi
    W32(c.esp + 0x3Cu, c.edx);  // 00670EDA mov [esp+0x3C], edx
    CallAt(c, R32(0x9224C0u), 0x00670EE4);  // 00670EDE call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 00670EE4 add esp, 0x2C
    c.eax = 0xD8F46512u;  // 00670EE7 mov eax, 0xD8F46512
    Push(c, c.eax);  // 00670EEC push eax
    Push(c, c.ecx);  // 00670EED push ecx
    c.eax = c.esp;  // 00670EEE mov eax, esp
    W32(c.eax, c.esi);  // 00670EF0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00670EF7);  // 00670EF2 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 00670EF7 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00670EFC add esp, 0x08
    if (c.eax != 0) {  // 00670F01 jz 0x00670F08
        c.eax = c.eax + 0x4u;  // 00670F03 add eax, 0x04
        goto loc_00670F0A;  // 00670F06 jmp 0x00670F0A
    }
    c.eax = 0u;  // 00670F08 xor eax, eax
loc_00670F0A:
    c.edx = R32(c.eax);  // 00670F0A mov edx, [eax]
    Push(c, 0xA2CE57Bu);  // 00670F0C push 0xA2CE57B
    Push(c, c.edx);  // 00670F11 push edx
    CallAt(c, R32(0x9221A4u), 0x00670F18);  // 00670F12 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00670F18 add esp, 0x08
    c.edi = Pop(c);  // 00670F1B pop edi
    c.esi = Pop(c);  // 00670F1C pop esi
    c.esp = c.esp + 0x30u;  // 00670F1D add esp, 0x30
    return Ret(c);  // 00670F20 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006644D0) { decomp::BroLvl_troina_WaitNotify_6644D0(ctx); }
DECOMP_FUNC(00664650) { decomp::BroLvl_troina_WaitTillLoop_664650(ctx); }
DECOMP_FUNC(00668910) { decomp::BroLvl_troina_WaitTillLoop_668910(ctx); }
DECOMP_FUNC(0066F1B0) { decomp::BroLvl_troina_WaitTill_66F1B0(ctx); }
DECOMP_FUNC(00675BBA) { decomp::BroLvl_troina_RunOnLoop_675BBA(ctx); }
DECOMP_FUNC(0067A560) { decomp::BroLvl_troina_WaitLoop_67A560(ctx); }
DECOMP_FUNC(0067CA80) { decomp::BroLvl_troina_WaitFrames_67CA80(ctx); }
DECOMP_FUNC(0068EFF0) { decomp::BroLvl_troina_Event1Shermans_WaitTill_68EFF0(ctx); }
DECOMP_FUNC(00670DF0) { decomp::BroLvl_troina_WaitTill_670DF0(ctx); }
